#include <stdio.h>
#include <stdlib.h>
#include <trexio.h>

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
    double energy; // Variable where the energy is read
    rc = trexio_read_nucleus_repulsion(trexio_file, &energy);
    // Check the return code to be sure reading was OK
    if (rc != TREXIO_SUCCESS)
    {
        printf("TREXIO Error reading nuclear repulsion energy:\n%s\n",
               trexio_string_of_error(rc));
        exit(1);
    }

    printf("Nuclear repulsion eng: %.4f au\n", energy);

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
        fprintf(stderr, "Malloc failed for value");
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

    // Free allocated memory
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