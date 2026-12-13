#include <stdio.h>
#include <stdlib.h>
#include <stdint.h> // Added for int32_t, int64_t
#include <trexio.h>
#include "mp2_hf.h"

int main(int argc, char *argv[])
{
    // Introduce filepath via argv
    if (argc < 2)
    { // argc argument count
        fprintf(stderr, "Error: Missing input TREXIO file");
        fprintf(stderr, "usage: %s <path_to_trexio_file>\n", argv[0]);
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

    // 2.2.4 Read electron counts and orbital numbers next:
    int32_t n_up = 0;
    rc = trexio_read_electron_up_num(trexio_file, &n_up);
    if (rc != TREXIO_SUCCESS)
    {
        printf("Error reading n_up: %s\n", trexio_string_of_error(rc));
        exit(1);
    }

    // 2.2.5 Reading 1 elec integrals
    //      Read number of MOs
    int32_t mo_num;
    rc = trexio_read_mo_num(trexio_file, &mo_num);
    if (rc != TREXIO_SUCCESS)
    {
        fprintf(stderr, "Error reading mo_num: %s\n", trexio_string_of_error(rc));
        exit(1);
    }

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

    // 2.2.6 Reading two elec integrals
    //      First get number of non-zero integrals
    int64_t n_integrals;
    rc = trexio_read_mo_2e_int_eri_size(trexio_file, &n_integrals);
    if (rc != TREXIO_SUCCESS)
    {
        fprintf(stderr, "Error: Reading number of integrals\n");
        exit(1);
    }

    //      Allocate memory for indices and values
    int32_t *const index = malloc(4 * n_integrals * sizeof(int32_t));
    if (index == NULL)
    {
        fprintf(stderr, "Malloc failed for index\n");
        exit(1);
    }

    double *const value = malloc(n_integrals * sizeof(double));
    if (value == NULL)
    {
        fprintf(stderr, "Malloc failed for value\n");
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
        fprintf(stderr, "Error reading 2 elec integrals: %s\n", trexio_string_of_error(rc));
        free(index);
        free(value); // free memory
        exit(1);
    }

    // Compute the 2 electron integral term
    double *eri = (double *)calloc((size_t)mo_num * mo_num * mo_num * mo_num, sizeof(double));
    if (eri == NULL)
    {
        fprintf(stderr, "Calloc failed for eri tensor\n");
        exit(1);
    }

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

    // MP2 Energy Calculation
    //      Read HF orbital energies:
    //      Allocate dynamically mem for 1D energ array on the heap
    double *mo_eng = (double *)malloc((size_t)mo_num * sizeof(double));
    if (mo_eng == NULL)
    {
        fprintf(stderr, "Malloc failed for MO energies\n");
        exit(1);
    }

    rc = trexio_read_mo_energy(trexio_file, mo_eng); // data is now declared as a 1D pointer not 2D array (double**)
    if (rc != TREXIO_SUCCESS)
    {
        fprintf(stderr, "Error reading MOs Energies: %s\n", trexio_string_of_error(rc));
        free(mo_eng); // free memory
        exit(1);
    }

    //      Compute the 1 electron integral term H_core and 2 electron integral
    //      Get the HF energy
    //      Get the E_MP2 correction and the Corrected energy:
    // Impute energy components
    EnergyResults res;
    res.e_nn = nuc_energy;
    res.e_1elec = get_1elec_hf(data, mo_num, n_up);
    res.e_2elec = get_2elec_hf(eri, mo_num, n_up);
    res.e_hf = res.e_nn + res.e_1elec + res.e_2elec;
    res.e_mp2_corr = get_mp2_corr(eri, mo_eng, mo_num, n_up);
    res.e_mp2_total = res.e_hf + res.e_mp2_corr;

    // Output results in the print table
    print_summary_table(filename, n_up, mo_num, &res);

    // Free allocated memory
    free(eri);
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