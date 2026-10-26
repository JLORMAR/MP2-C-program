#include <stdio.h>
#include <stdlib.h>
#include <stdint.h> // Added for int32_t, int64_t
#include <trexio.h>

//      Helper function to SET a value at (i, j, k, l) --> i * N**3 + j * N**2 + k * N + l
void set_eri(double *eri, int32_t N, int32_t i, int32_t j, int32_t k, int32_t l, double val)
{
    size_t idx = (size_t)i * N * N * N + (size_t)j * N * N + (size_t)k * N + (size_t)l;
    eri[idx] = val;
}

//      Helper function to READ a value from (i, j, k, l)
double get_eri(const double *eri, int32_t N, int32_t i, int32_t j, int32_t k, int32_t l)
{
    size_t idx = (size_t)i * N * N * N + (size_t)j * N * N + (size_t)k * N + (size_t)l;
    return eri[idx];
}

//      HF 2 electr integral
double get_2elec_hf(const double *eri, int32_t N, int32_t n)
{
    double e_2e = 0.0;

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            size_t idx_coul = (size_t)i * N * N * N + (size_t)j * N * N + (size_t)i * N + (size_t)j;
            size_t idx_exch = (size_t)i * N * N * N + (size_t)j * N * N + (size_t)j * N + (size_t)i;

            e_2e += 2.0 * eri[idx_coul] - eri[idx_exch];
        }
    }
    return e_2e;
}

double get_mp2_corr(const double *eri, const double *mo_eng, int32_t N, int32_t n)
{
    double mp2 = 0.0;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            for (int a = n; a < N; a++)
            {
                for (int b = n; b < N; b++)
                {
                    size_t idx_coul = (size_t)i * N * N * N + (size_t)j * N * N + (size_t)a * N + (size_t)b;
                    size_t idx_exch = (size_t)i * N * N * N + (size_t)j * N * N + (size_t)b * N + (size_t)a;
                    double e_diff = 0.0;
                    e_diff = mo_eng[i] + mo_eng[j] - mo_eng[a] - mo_eng[b];
                    mp2 += eri[idx_coul] * (2.0 * eri[idx_coul] - eri[idx_exch]) / e_diff;
                }
            }
        }
    }
    return mp2;
}

int main(int argc, char *argv[])
{
    // Introduce filepath via argv
    if (argc < 2)
    { // argc argument count
        fprintf(stderr, "Error: Missing input TREXIO file");
        fprintf(stderr, "Usage: %s <path_to_trexio_file>\n", argv[0]);
        return 1;
    }

    const char *filename = argv[1];

    // Open trexio file
    trexio_exit_code rc; // TREXIO return code
    trexio_t *trexio_file = trexio_open(filename, 'r', TREXIO_AUTO, &rc);
    if (rc != TREXIO_SUCCESS)
    {
        printf("TREXIO Error: %s\n", trexio_string_of_error(rc));
        exit(1);
    }

    // 2.2.3 Read nuclear repulsion energy
    double nuc_energy; // Variable where the energy is read
    rc = trexio_read_nucleus_repulsion(trexio_file, &nuc_energy);
    // Check the return code to be sure reading was OK
    if (rc != TREXIO_SUCCESS)
    {
        printf("TREXIO Error reading nuclear repulsion energy:\n%s\n",
               trexio_string_of_error(rc));
        exit(1);
    }

    printf("Nuclear repulsion eng: %.4f au\n", nuc_energy);

    // 2.2.4 Read electron counts and orbital numbers next:
    int32_t n_up = 0;
    rc = trexio_read_electron_up_num(trexio_file, &n_up);
    if (rc != TREXIO_SUCCESS)
    {
        printf("Error reading n_up: %s\n", trexio_string_of_error(rc));
        exit(1);
    }
    printf("Number of occupied orbitals (N_occ): %d\n", n_up);

    // 2.2.5 Reading 1 elec integrals
    //      Read number of MOs
    int32_t mo_num;
    rc = trexio_read_mo_num(trexio_file, &mo_num);
    if (rc != TREXIO_SUCCESS)
    {
        fprintf(stderr, "Error leyendo mo_num: %s\n", trexio_string_of_error(rc));
        exit(1);
    }
    printf("Number of Molec Orbitals (MOs): %d\n", mo_num);

    //      Allocate dynamically mem for that matrix
    double *data = (double *)malloc((size_t)mo_num * mo_num * sizeof(double));
    if (data == NULL)
    {
        fprintf(stderr, "Malloc failed for one electron integrals matrix\n");
        exit(1);
    }

    rc = trexio_read_mo_1e_int_core_hamiltonian(trexio_file, data); // data is now declared as a 1D pointer not 2D array (double**)
    if (rc != TREXIO_SUCCESS)
    {
        fprintf(stderr, "Error reading 1 elec integrals: %s\n", trexio_string_of_error(rc));
        free(data); // free memory
        exit(1);
    }
    printf("first element of the core Hamiltonian matrix[0][0]: %.5f\n", data[0]);

    // Compute the 1 electron integral term H_core
    double hcore = 0.0;
    for (int i = 0; i < n_up; i++)
    {
        hcore += data[mo_num * i + i]; // look for diagonal terms Hii in the 1 D array in mem
    }
    hcore *= 2;
    printf("One electron term (Hcore): %.8f\n", hcore);

    // 2.2.6 Reading two elec integrals
    //      First get number of non-zero integrals
    int64_t n_integrals;
    rc = trexio_read_mo_2e_int_eri_size(trexio_file, &n_integrals);
    if (rc != TREXIO_SUCCESS)
    {
        fprintf(stderr, "Error: Reading number of integrals\n");
        exit(1);
    }
    printf("Number of non-zero 2 elec integrals: %ld\n", n_integrals);

    //      Allocate memory for indices and values
    int32_t *const index = malloc(4 * n_integrals * sizeof(int32_t));
    if (index == NULL)
    {
        fprintf(stderr, "Malloc failed for index");
        exit(1);
    }

    double *const value = malloc(n_integrals * sizeof(double));
    if (value == NULL)
    {
        fprintf(stderr, "Maladdgiloc failed for value");
        exit(1);
    }

    //      Read the 2 elec Integrals
    rc = trexio_read_mo_2e_int_eri(trexio_file,
                                   0,            // offset_file
                                   &n_integrals, // buffer_size
                                   index,
                                   value);
    if (rc != TREXIO_SUCCESS)
    {
        fprintf(stderr, "Error reading 1 elec integrals: %s\n", trexio_string_of_error(rc));
        free(index);
        free(value); // free memory
        exit(1);
    }
    //       For the first integral (p = 0):
    printf("Two electron integral indices i:%d j:%d k:%d l:%d\n",
           index[0], index[1], index[2], index[3]);

    printf("Value for first indices: %.8f\n", value[0]);

    // Compute the 2 electron integral term
    double *eri = (double *)calloc((size_t)mo_num * mo_num * mo_num * mo_num, sizeof(double));

    //      Unpack the trexio integrals into 8 symm terms
    for (int64_t n = 0; n < n_integrals; n++)
    {
        int32_t i = index[4 * n + 0];
        int32_t j = index[4 * n + 1];
        int32_t k = index[4 * n + 2];
        int32_t l = index[4 * n + 3];
        double val = value[n];

        // Assign 'val' to all 8 permutational symmetry equivalents:
        // <ij|kl>, <il|kj>, <kl|ij>, <kj|il>, <ji|lk>, <li|jk>, <lk|ji>, <jk|li>
        set_eri(eri, mo_num, i, j, k, l, val);
        set_eri(eri, mo_num, i, l, k, j, val);
        set_eri(eri, mo_num, k, l, i, j, val);
        set_eri(eri, mo_num, k, j, i, l, val);
        set_eri(eri, mo_num, j, i, l, k, val);
        set_eri(eri, mo_num, l, i, j, k, val);
        set_eri(eri, mo_num, l, k, j, i, val);
        set_eri(eri, mo_num, j, k, l, i, val);
    }

    double hf_energy;
    hf_energy = nuc_energy + hcore + get_2elec_hf(eri, mo_num, n_up);
    printf("The HF energy is %.8f\n", hf_energy);

    // MP2 Energy Calculation
    //      Read HF orbital energies:
    //      Allocate dynamically mem for 1D energ array on the heap
    double *mo_eng = (double *)malloc((size_t)mo_num * sizeof(double));
    if (mo_eng == NULL)
    {
        fprintf(stderr, "Malloc failed for one electron integrals matrix\n");
        exit(1);
    }

    rc = trexio_read_mo_energy(trexio_file, mo_eng); // data is now declared as a 1D pointer not 2D array (double**)
    if (rc != TREXIO_SUCCESS)
    {
        fprintf(stderr, "Error reading MOs Energies: %s\n", trexio_string_of_error(rc));
        free(mo_eng); // free memory
        exit(1);
    }

    //      Get the E_MP2 correction and the Corrected energy:
    double mp2_energy;
    double mp2_correction;
    mp2_correction = get_mp2_corr(eri, mo_eng, mo_num, n_up);
    mp2_energy = mp2_correction + hf_energy;

    printf("The MP2 correction energy is %.8f\n", mp2_correction);
    printf("The MP2 energy (E_HF + MP2_corr) is %.8f\n", mp2_energy);

    // Free allocated memory
    free(mo_eng);
    free(data);
    free(index);
    free(value);
    data = NULL;

    // Close trexio file
    rc = trexio_close(trexio_file);
    if (rc != TREXIO_SUCCESS)
    {
        printf("TREXIO Error: %s\n", trexio_string_of_error(rc));
        exit(1);
    }
    trexio_file = NULL;

    return 0;
}