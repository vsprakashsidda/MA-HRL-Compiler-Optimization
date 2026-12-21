/* ========================================================================= */
/* High-Performance Computing (HPC) Numerical Solver Stress Engine          */
/* 60 Dense Matrix Solver Kernels with Unrolled Vector Pipelines (~1.5 MB)   */
/* ========================================================================= */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
static volatile double global_acc = 1.0;

double hpc_solver_module_1(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_2(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_3(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.003;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.003;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.003;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.003;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.003;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.003;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.003;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.003;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.003;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.003;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.003;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.003;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.003;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.003;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.003;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.003;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_4(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_5(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.005;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.005;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.005;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.005;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.005;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.005;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.005;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.005;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.005;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.005;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.005;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.005;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.005;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.005;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.005;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.005;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_6(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.006;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.006;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.006;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.006;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.006;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.006;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.006;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.006;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.006;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.006;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.006;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.006;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.006;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.006;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.006;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.006;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_7(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.007;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.007;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.007;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.007;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.007;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.007;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.007;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.007;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.007;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.007;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.007;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.007;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.007;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.007;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.007;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.007;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_8(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.008;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.008;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.008;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.008;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.008;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.008;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.008;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.008;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.008;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.008;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.008;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.008;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.008;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.008;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.008;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.008;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_9(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.009000000000000001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.009000000000000001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.009000000000000001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.009000000000000001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.009000000000000001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.009000000000000001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.009000000000000001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.009000000000000001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.009000000000000001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.009000000000000001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.009000000000000001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.009000000000000001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.009000000000000001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.009000000000000001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.009000000000000001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.009000000000000001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_10(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.01;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.01;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.01;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.01;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.01;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.01;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.01;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.01;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.01;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.01;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.01;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.01;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.01;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.01;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.01;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.01;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_11(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.011;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.011;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.011;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.011;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.011;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.011;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.011;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.011;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.011;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.011;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.011;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.011;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.011;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.011;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.011;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.011;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_12(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.012;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.012;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.012;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.012;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.012;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.012;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.012;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.012;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.012;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.012;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.012;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.012;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.012;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.012;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.012;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.012;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_13(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.013000000000000001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.013000000000000001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.013000000000000001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.013000000000000001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.013000000000000001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.013000000000000001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.013000000000000001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.013000000000000001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.013000000000000001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.013000000000000001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.013000000000000001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.013000000000000001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.013000000000000001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.013000000000000001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.013000000000000001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.013000000000000001;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_14(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.014;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.014;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.014;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.014;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.014;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.014;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.014;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.014;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.014;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.014;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.014;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.014;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.014;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.014;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.014;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.014;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_15(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.015;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.015;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.015;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.015;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.015;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.015;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.015;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.015;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.015;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.015;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.015;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.015;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.015;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.015;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.015;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.015;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_16(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.016;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.016;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.016;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.016;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.016;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.016;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.016;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.016;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.016;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.016;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.016;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.016;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.016;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.016;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.016;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.016;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_17(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.017;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.017;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.017;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.017;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.017;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.017;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.017;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.017;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.017;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.017;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.017;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.017;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.017;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.017;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.017;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.017;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_18(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.018000000000000002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.018000000000000002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.018000000000000002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.018000000000000002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.018000000000000002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.018000000000000002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.018000000000000002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.018000000000000002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.018000000000000002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.018000000000000002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.018000000000000002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.018000000000000002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.018000000000000002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.018000000000000002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.018000000000000002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.018000000000000002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_19(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.019;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.019;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.019;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.019;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.019;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.019;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.019;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.019;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.019;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.019;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.019;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.019;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.019;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.019;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.019;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.019;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_20(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.02;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.02;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.02;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.02;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.02;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.02;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.02;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.02;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.02;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.02;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.02;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.02;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.02;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.02;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.02;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.02;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_21(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.021;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.021;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.021;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.021;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.021;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.021;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.021;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.021;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.021;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.021;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.021;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.021;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.021;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.021;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.021;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.021;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_22(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.022;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.022;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.022;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.022;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.022;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.022;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.022;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.022;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.022;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.022;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.022;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.022;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.022;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.022;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.022;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.022;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_23(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.023;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.023;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.023;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.023;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.023;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.023;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.023;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.023;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.023;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.023;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.023;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.023;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.023;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.023;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.023;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.023;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_24(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.024;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.024;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.024;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.024;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.024;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.024;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.024;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.024;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.024;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.024;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.024;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.024;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.024;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.024;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.024;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.024;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_25(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.025;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.025;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.025;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.025;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.025;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.025;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.025;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.025;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.025;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.025;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.025;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.025;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.025;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.025;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.025;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.025;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_26(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.026000000000000002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.026000000000000002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.026000000000000002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.026000000000000002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.026000000000000002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.026000000000000002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.026000000000000002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.026000000000000002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.026000000000000002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.026000000000000002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.026000000000000002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.026000000000000002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.026000000000000002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.026000000000000002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.026000000000000002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.026000000000000002;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_27(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.027;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.027;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.027;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.027;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.027;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.027;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.027;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.027;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.027;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.027;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.027;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.027;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.027;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.027;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.027;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.027;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_28(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.028;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.028;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.028;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.028;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.028;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.028;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.028;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.028;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.028;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.028;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.028;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.028;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.028;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.028;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.028;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.028;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_29(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.029;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.029;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.029;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.029;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.029;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.029;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.029;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.029;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.029;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.029;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.029;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.029;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.029;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.029;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.029;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.029;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_30(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.03;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.03;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.03;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.03;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.03;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.03;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.03;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.03;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.03;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.03;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.03;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.03;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.03;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.03;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.03;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.03;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_31(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.031;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.031;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.031;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.031;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.031;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.031;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.031;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.031;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.031;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.031;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.031;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.031;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.031;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.031;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.031;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.031;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_32(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.032;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.032;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.032;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.032;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.032;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.032;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.032;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.032;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.032;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.032;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.032;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.032;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.032;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.032;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.032;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.032;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_33(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.033;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.033;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.033;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.033;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.033;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.033;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.033;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.033;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.033;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.033;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.033;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.033;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.033;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.033;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.033;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.033;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_34(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.034;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.034;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.034;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.034;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.034;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.034;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.034;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.034;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.034;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.034;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.034;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.034;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.034;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.034;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.034;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.034;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_35(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.035;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.035;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.035;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.035;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.035;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.035;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.035;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.035;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.035;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.035;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.035;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.035;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.035;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.035;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.035;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.035;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_36(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.036000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.036000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.036000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.036000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.036000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.036000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.036000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.036000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.036000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.036000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.036000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.036000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.036000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.036000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.036000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.036000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_37(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.037;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.037;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.037;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.037;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.037;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.037;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.037;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.037;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.037;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.037;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.037;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.037;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.037;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.037;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.037;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.037;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_38(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.038;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.038;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.038;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.038;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.038;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.038;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.038;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.038;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.038;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.038;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.038;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.038;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.038;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.038;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.038;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.038;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_39(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.039;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.039;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.039;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.039;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.039;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.039;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.039;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.039;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.039;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.039;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.039;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.039;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.039;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.039;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.039;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.039;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_40(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.04;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.04;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.04;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.04;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.04;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.04;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.04;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.04;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.04;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.04;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.04;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.04;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.04;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.04;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.04;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.04;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_41(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.041;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.041;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.041;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.041;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.041;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.041;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.041;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.041;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.041;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.041;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.041;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.041;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.041;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.041;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.041;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.041;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_42(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.042;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.042;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.042;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.042;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.042;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.042;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.042;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.042;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.042;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.042;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.042;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.042;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.042;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.042;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.042;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.042;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_43(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.043000000000000003;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.043000000000000003;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.043000000000000003;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.043000000000000003;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.043000000000000003;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.043000000000000003;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.043000000000000003;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.043000000000000003;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.043000000000000003;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.043000000000000003;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.043000000000000003;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.043000000000000003;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.043000000000000003;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.043000000000000003;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.043000000000000003;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.043000000000000003;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_44(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.044;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.044;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.044;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.044;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.044;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.044;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.044;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.044;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.044;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.044;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.044;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.044;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.044;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.044;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.044;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.044;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_45(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.045;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.045;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.045;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.045;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.045;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.045;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.045;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.045;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.045;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.045;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.045;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.045;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.045;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.045;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.045;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.045;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_46(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.046;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.046;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.046;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.046;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.046;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.046;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.046;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.046;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.046;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.046;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.046;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.046;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.046;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.046;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.046;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.046;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_47(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.047;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.047;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.047;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.047;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.047;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.047;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.047;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.047;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.047;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.047;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.047;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.047;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.047;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.047;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.047;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.047;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_48(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.048;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.048;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.048;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.048;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.048;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.048;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.048;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.048;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.048;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.048;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.048;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.048;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.048;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.048;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.048;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.048;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_49(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.049;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.049;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.049;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.049;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.049;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.049;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.049;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.049;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.049;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.049;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.049;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.049;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.049;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.049;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.049;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.049;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_50(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.05;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.05;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.05;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.05;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.05;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.05;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.05;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.05;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.05;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.05;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.05;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.05;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.05;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.05;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.05;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.05;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_51(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.051000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.051000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.051000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.051000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.051000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.051000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.051000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.051000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.051000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.051000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.051000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.051000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.051000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.051000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.051000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.051000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_52(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.052000000000000005;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.052000000000000005;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.052000000000000005;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.052000000000000005;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.052000000000000005;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.052000000000000005;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.052000000000000005;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.052000000000000005;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.052000000000000005;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.052000000000000005;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.052000000000000005;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.052000000000000005;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.052000000000000005;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.052000000000000005;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.052000000000000005;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.052000000000000005;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_53(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.053;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.053;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.053;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.053;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.053;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.053;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.053;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.053;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.053;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.053;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.053;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.053;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.053;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.053;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.053;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.053;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_54(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.054;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.054;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.054;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.054;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.054;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.054;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.054;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.054;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.054;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.054;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.054;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.054;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.054;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.054;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.054;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.054;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_55(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.055;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.055;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.055;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.055;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.055;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.055;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.055;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.055;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.055;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.055;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.055;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.055;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.055;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.055;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.055;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.055;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_56(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.056;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.056;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.056;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.056;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.056;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.056;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.056;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.056;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.056;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.056;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.056;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.056;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.056;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.056;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.056;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.056;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_57(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.057;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.057;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.057;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.057;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.057;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.057;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.057;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.057;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.057;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.057;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.057;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.057;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.057;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.057;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.057;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.057;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_58(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.058;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.058;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.058;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.058;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.058;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.058;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.058;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.058;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.058;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.058;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.058;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.058;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.058;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.058;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.058;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.058;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_59(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.059000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.059000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.059000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.059000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.059000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.059000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.059000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.059000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.059000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.059000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.059000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.059000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.059000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.059000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.059000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.059000000000000004;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}

double hpc_solver_module_60(double *A, double *b, int n) {
    double acc = 0.0;
    for (int iter = 0; iter < 40; iter++) {
        for (int i = 0; i < n; i++) {
            double row_sum = 0.0;
            row_sum += A[i * n + ((i + 0) % n)] * b[(i + 0) % n] * 0.999 + 0.06;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 1) % n)] * b[(i + 1) % n] * 0.999 + 0.06;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 2) % n)] * b[(i + 2) % n] * 0.999 + 0.06;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 3) % n)] * b[(i + 3) % n] * 0.999 + 0.06;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 4) % n)] * b[(i + 4) % n] * 0.999 + 0.06;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 5) % n)] * b[(i + 5) % n] * 0.999 + 0.06;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 6) % n)] * b[(i + 6) % n] * 0.999 + 0.06;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 7) % n)] * b[(i + 7) % n] * 0.999 + 0.06;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 8) % n)] * b[(i + 8) % n] * 0.999 + 0.06;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 9) % n)] * b[(i + 9) % n] * 0.999 + 0.06;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 10) % n)] * b[(i + 10) % n] * 0.999 + 0.06;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 11) % n)] * b[(i + 11) % n] * 0.999 + 0.06;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 12) % n)] * b[(i + 12) % n] * 0.999 + 0.06;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 13) % n)] * b[(i + 13) % n] * 0.999 + 0.06;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 14) % n)] * b[(i + 14) % n] * 0.999 + 0.06;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            row_sum += A[i * n + ((i + 15) % n)] * b[(i + 15) % n] * 0.999 + 0.06;
            b[i] = b[i] * 0.9999 + row_sum * 0.0001;
            acc += row_sum;
        }
    }
    return acc;
}


int main() {
    printf("[HPC Matrix Stress Engine] Initializing 60 Numerical Solver Kernels...\n");
    int n = 128;
    double *A = (double *)malloc(n * n * sizeof(double));
    double *b = (double *)malloc(n * sizeof(double));
    for (int i = 0; i < n * n; i++) A[i] = sin((double)i * 0.05);
    for (int i = 0; i < n; i++) b[i] = cos((double)i * 0.02);

    double total = 0.0;

    total += hpc_solver_module_1(A, b, n);
    total += hpc_solver_module_2(A, b, n);
    total += hpc_solver_module_3(A, b, n);
    total += hpc_solver_module_4(A, b, n);
    total += hpc_solver_module_5(A, b, n);
    total += hpc_solver_module_6(A, b, n);
    total += hpc_solver_module_7(A, b, n);
    total += hpc_solver_module_8(A, b, n);
    total += hpc_solver_module_9(A, b, n);
    total += hpc_solver_module_10(A, b, n);
    total += hpc_solver_module_11(A, b, n);
    total += hpc_solver_module_12(A, b, n);
    total += hpc_solver_module_13(A, b, n);
    total += hpc_solver_module_14(A, b, n);
    total += hpc_solver_module_15(A, b, n);
    total += hpc_solver_module_16(A, b, n);
    total += hpc_solver_module_17(A, b, n);
    total += hpc_solver_module_18(A, b, n);
    total += hpc_solver_module_19(A, b, n);
    total += hpc_solver_module_20(A, b, n);
    total += hpc_solver_module_21(A, b, n);
    total += hpc_solver_module_22(A, b, n);
    total += hpc_solver_module_23(A, b, n);
    total += hpc_solver_module_24(A, b, n);
    total += hpc_solver_module_25(A, b, n);
    total += hpc_solver_module_26(A, b, n);
    total += hpc_solver_module_27(A, b, n);
    total += hpc_solver_module_28(A, b, n);
    total += hpc_solver_module_29(A, b, n);
    total += hpc_solver_module_30(A, b, n);
    total += hpc_solver_module_31(A, b, n);
    total += hpc_solver_module_32(A, b, n);
    total += hpc_solver_module_33(A, b, n);
    total += hpc_solver_module_34(A, b, n);
    total += hpc_solver_module_35(A, b, n);
    total += hpc_solver_module_36(A, b, n);
    total += hpc_solver_module_37(A, b, n);
    total += hpc_solver_module_38(A, b, n);
    total += hpc_solver_module_39(A, b, n);
    total += hpc_solver_module_40(A, b, n);
    total += hpc_solver_module_41(A, b, n);
    total += hpc_solver_module_42(A, b, n);
    total += hpc_solver_module_43(A, b, n);
    total += hpc_solver_module_44(A, b, n);
    total += hpc_solver_module_45(A, b, n);
    total += hpc_solver_module_46(A, b, n);
    total += hpc_solver_module_47(A, b, n);
    total += hpc_solver_module_48(A, b, n);
    total += hpc_solver_module_49(A, b, n);
    total += hpc_solver_module_50(A, b, n);
    total += hpc_solver_module_51(A, b, n);
    total += hpc_solver_module_52(A, b, n);
    total += hpc_solver_module_53(A, b, n);
    total += hpc_solver_module_54(A, b, n);
    total += hpc_solver_module_55(A, b, n);
    total += hpc_solver_module_56(A, b, n);
    total += hpc_solver_module_57(A, b, n);
    total += hpc_solver_module_58(A, b, n);
    total += hpc_solver_module_59(A, b, n);
    total += hpc_solver_module_60(A, b, n);

    free(A);
    free(b);
    printf("[HPC Matrix Stress Engine] Computed Total Energy: %.4f\n", total);
    printf("[HPC Matrix Stress Engine] Completed Successfully!\n");
    return 0;
}
