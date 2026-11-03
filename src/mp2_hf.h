#ifndef MP2_HF_H
#define MP2_HF_H

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include <trexio.h>

typedef struct
{
    double e_nn;
    double e_1elec;
    double e_2elec;
    double e_hf;
    double e_mp2_corr;
    double e_mp2_total;
} EnergyResults;

//  helper functions for 4D ERI tensor indexing
void set_eri(double *eri, int32_t N, int32_t i, int32_t j, int32_t k, int32_t l, double val);
double get_eri(const double *eri, int32_t N, int32_t i, int32_t j, int32_t k, int32_t l);
double get_1elec_hf(const double *data, int32_t N, int32_t n);
double get_2elec_hf(const double *eri, int32_t N, int32_t n);
double get_mp2_corr(const double *eri, const double *mo_eng, int32_t N, int32_t n);
void print_summary_table(const char *filename, int32_t n_up, int32_t mo_num, const EnergyResults *res);

#endif // MP2_HF_H