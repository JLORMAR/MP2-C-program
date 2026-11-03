#include "mp2_hf.h"

// Hartree Fock energy functions
double get_1elec_hf(const double *data, int32_t N, int32_t n)
{
    double h_core = 0.0;
    for (int i = 0; i < n; i++)
    {
        h_core += data[N * i + i]; // look for diagonal terms Hii in the 1 D array in mem
    }
    return 2.0 * h_core;
}

// Helper function to SET a value at /(i, j, k, l) --> i * N**3 + j * N**2 + k * N + l
void set_eri(double *eri, int32_t N, int32_t i, int32_t j, int32_t k, int32_t l, double val)
{
    size_t idx = (size_t)i * N * N * N + (size_t)j * N * N + (size_t)k * N + (size_t)l;
    eri[idx] = val;
}

//  function to GET a value at (i, j, k, l) from the 4D ERI tensor
double get_eri(const double *eri, int32_t N, int32_t i, int32_t j, int32_t k, int32_t l)
{
    size_t idx = (size_t)i * N * N * N + (size_t)j * N * N + (size_t)k * N + (size_t)l;
    return eri[idx];
}

double get_2elec_hf(const double *eri, int32_t N, int32_t n)
{
    double e_2elec = 0.0;

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            size_t idx_coul = (size_t)i * N * N * N + (size_t)j * N * N + (size_t)i * N + (size_t)j;
            size_t idx_exch = (size_t)i * N * N * N + (size_t)j * N * N + (size_t)j * N + (size_t)i;

            e_2elec += 2.0 * eri[idx_coul] - eri[idx_exch];
        }
    }
    return e_2elec;
}

// Calculate closed-shell MP2 correction energy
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

// Print formatted calculation summary
void print_summary_table(const char *filename, int32_t n_up, int32_t mo_num, const EnergyResults *res)
{
    printf("\n===========================================================\n");
    printf("         QUANTUM CHEMISTRY MP2 ENERGY CALCULATION           \n");
    printf("                    Made by Jaime Lorente-Martinez                            \n");
    printf("===========================================================\n");
    printf(" Input file               : %s\n", filename);
    printf(" Occupied orbitals        : %d\n", n_up);
    printf(" Molecular orbitals      : %d\n", mo_num);
    printf(" Virtual orbitals         : %d\n", mo_num - n_up);
    printf("-----------------------------------------------------------\n");
    printf(" Energy components (a.u.):\n");
    printf("   Nuclear repulsion          : %17.8f\n", res->e_nn);
    printf("   One-electron term          : %17.8f\n", res->e_1elec);
    printf("   Two-electron term          : %17.8f\n", res->e_2elec);
    printf("-----------------------------------------------------------\n");
    printf("   Hartree-Fock energy        : %17.8f\n", res->e_hf);
    printf("   MP2 correction             : %17.8f\n", res->e_mp2_corr);
    printf("===========================================================\n");
    printf("   TOTAL MP2 ENERGY           : %17.8f a.u.\n", res->e_mp2_total);
    printf("===========================================================\n\n");
}