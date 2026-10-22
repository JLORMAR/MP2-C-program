#include <stdio.h>
#include <stdlib.h>
#include <trexio.h>

int main(int argc, char *argv[])
{
    // Introduce filepath via argv
    if (argc < 2) // argc argument count
    {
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

    // 1. Read nuclear repulsion energy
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

    // 2. Read electron counts and orbital numbers next:
    int32_t n_up = 0;
    rc = trexio_read_electron_up_num(trexio_file, &n_up);
    if (rc != TREXIO_SUCCESS)
    {
        printf("Error reading n_up: %s\n", trexio_string_of_error(rc));
        exit(1);
    }
    printf("Number of occupied orbitals (N_occ): %d\n", n_up);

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