#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<omp.h>

static double f(double x) { return 4.0 / (1.0 + x * x); }

static double trapezoid(double a, double b, long n, double dx) {
    double s = 0.5 * (f(a) + f(b));
    for (long k = 1; k < n; k++)
        s += f(a + k * dx);
    return s * dx;
}

int main(int argc, char* argv[]){
#ifdef _OPENMP
    printf("OpenMP supported %d", _OPENMP);
#endif
    int myid, num_procs, num_threads;

    num_procs = omp_get_num_procs();
    printf("Available processors: %d", num_procs);

    omp_set_num_threads(2);
    num_threads = omp_get_num_threaads();
    printf("Available threads: %d", num_threads);

    long N, local_N, start;
    double dx;
    double work;
    double work_table[size];


    return 0;
}