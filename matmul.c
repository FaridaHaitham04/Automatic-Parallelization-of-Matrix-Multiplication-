#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <stddef.h>

#ifndef LOOP_ORDER
#define LOOP_ORDER 0
#endif

static void multiply(int n, const double *restrict A,
                     const double *restrict B, double *restrict C) {
#if LOOP_ORDER == 0
    for (int i=0; i<n; i++)
        for (int j=0; j<n; j++) {
            double sum=0.0;
            for (int k=0; k<n; k++)
                sum += A[(size_t)i*n+k] * B[(size_t)k*n+j];
            C[(size_t)i*n+j]=sum;
        }
#else
    for (int i=0; i<n; i++)
        for (int k=0; k<n; k++) {
            double a=A[(size_t)i*n+k];
            for (int j=0; j<n; j++)
                C[(size_t)i*n+j] += a * B[(size_t)k*n+j];
        }
#endif
}

static double now_seconds(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (double)t.tv_sec + 1e-9*(double)t.tv_nsec;
}

int main(int argc, char **argv) {
    int n = argc > 1 ? atoi(argv[1]) : 1000;
    if (n <= 0) return 2;
    size_t m=(size_t)n*n;
    double *A=malloc(m*sizeof(*A)), *B=malloc(m*sizeof(*B));
    double *C=calloc(m,sizeof(*C));
    if (!A || !B || !C) { fprintf(stderr,"Allocation failed\\n"); return 2; }

    for (size_t x=0; x<m; x++) {
        A[x]=(double)(x%100)/10.0;
        B[x]=(double)(x%77)/7.0;
    }

    double t0=now_seconds();
    multiply(n,A,B,C);
    double elapsed=now_seconds()-t0;

    /* Paper's fixed all-ones-vector Freivalds-style sanity check. */
    int ok=1;
    double *Bv=calloc((size_t)n,sizeof(*Bv));
    if (!Bv) return 2;
    for (int i=0;i<n;i++)
        for (int j=0;j<n;j++)
            Bv[i]+=B[(size_t)i*n+j];

    for (int i=0;i<n;i++) {
        double left=0.0, right=0.0;
        for (int j=0;j<n;j++) {
            left += C[(size_t)i*n+j];
            right += A[(size_t)i*n+j]*Bv[j];
        }
        if (fabs(left-right)>1e-9*fabs(right)+1e-9) ok=0;
    }
    printf("%.9f %s\\n",elapsed,ok?"PASS":"FAIL");
    free(A); free(B); free(C); free(Bv);
    return ok?0:1;
}
