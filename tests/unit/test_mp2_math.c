#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "../../src/mp2_hf.h"

#define TOL 1e-6

static int n_pass = 0, n_fail = 0;

// prints one table row and updates the counters
static void check(const char *name, double expected, double result)
{
    double diff = fabs(result - expected);
    int ok = diff < TOL;

    printf("%-28s %14.8f %14.8f %10.2e   %s\n",
           name, expected, result, diff, ok ? "PASS" : "FAIL");

    if (ok)
        n_pass++;
    else
        n_fail++;
}

void test_1elec_hf()
{
    int32_t N = 2, n = 1;

    // core Hamiltonian 2x2: H00 = -1.5, H11 = 0.5
    double data[4] = {-1.5, 0.0,
                      0.0, 0.5};

    // expected: 2 * H00 = -3.0
    check("get_1elec_hf", -3.0, get_1elec_hf(data, N, n));
}

void test_1elec_off_diagonal()
{
    int32_t N = 2, n = 1;

    // core Hamiltonian 2x2 with non-zero off-diagonal terms:
    // H00 = -1.5, H01 = 42.0, H10 = 42.0, H11 = 0.5
    double data[4] = {-1.5, 42.0,
                      42.0,  0.5};

    // expected: 2 * H00 = -3.0 (off-diagonal elements must not contribute)
    check("test_1elec_off_diagonal", -3.0, get_1elec_hf(data, N, n));
}

void test_2elec_hf()
{
    int32_t N = 2, n = 1;
    double *eri = calloc(16, sizeof(double));

    set_eri(eri, N, 0, 0, 0, 0, 0.8);

    // expected: 2*J00 - K00 = 2*0.8 - 0.8 = 0.8
    check("get_2elec_hf", 0.8, get_2elec_hf(eri, N, n));
    free(eri);
}

void test_mp2_corr()
{
    int32_t N = 2, n = 1;
    double mo_eng[2] = {-0.5, 0.5}; // occupied, virtual
    double *eri = calloc(16, sizeof(double));

    set_eri(eri, N, 0, 0, 1, 1, 0.2);

    // numerator = 0.2 * (2*0.2 - 0.2) = 0.04
    // denominator = 2*(-0.5) - 2*(0.5) = -2.0  ->  E = -0.02
    check("get_mp2_corr", -0.02, get_mp2_corr(eri, mo_eng, N, n));
    free(eri);
}

void test_mp2_negative_definite()
{
    int32_t N = 2, n = 1;
    // e_occ = -1.0, e_virt = 1.0 -> denominator = (-1.0 - 1.0 - 1.0 - 1.0) = -4.0
    double mo_eng[2] = {-1.0, 1.0};
    double *eri = calloc(16, sizeof(double));

    // (i j | a b) = (0 0 | 1 1) = 0.3
    set_eri(eri, N, 0, 0, 1, 1, 0.3);

    // Numerator = (00|11) * [2*(00|11) - (00|11)] = 0.3 * (0.6 - 0.3) = 0.09
    // E_MP2 = 0.09 / -4.0 = -0.0225 (strictly negative correlation energy)
    check("test_mp2_negative_definite", -0.0225, get_mp2_corr(eri, mo_eng, N, n));
    free(eri);
}

int main()
{
    printf("=======================================================================\n");
    printf(" Running MP2 unit tests   (tolerance = %.0e Eh)\n", TOL);
    printf("=======================================================================\n");
    printf("%-28s %14s %14s %10s   %s\n",
           "Test", "Expected", "Calculated", "|Diff|", "Status");
    printf("---------------------------------------------------------------------\n");

    test_1elec_hf();
    test_1elec_off_diagonal();
    test_2elec_hf();
    test_mp2_corr();
    test_mp2_negative_definite();

    printf("=======================================================================\n");
    printf(" Summary: %d passed, %d failed\n", n_pass, n_fail);
    printf("=======================================================================\n\n");

    return n_fail ? 1 : 0;
}