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

    myid = omp_get_thread_num();
    printf("Sequential part 1, myid = %d\n", myid);

    int i;
    long N, start;
    double dx;
    double work = 0.0;
    long segments = N / num_threads;
    long remainder = N % num_threads;
    long bounds[num_threads+1];
    long local_N = 0;
    bounds[0] = 0;
    dx = 1.0/N;

    for (int k = 0; k < num_threads; k++){
        bounds[k+1] = bounds[k] + segments + (k < remainder ? 1 : 0);
    }

    #pragma omp parallel shared(N, bounds, segment, dx) private(myid, local_N)

    {
        myid = omp_get_thread_num();
        printf("Parallel part, myid = %d\n", myid);

        #pragma omp for
            for (i = 1; i < num_threads; i++){
                local_N = bounds[j+1] - bounds[j];
                work += trapezoid(bounds[i] * dx, (bounds[i] + local_N) * dx, local_N, dx);
            }
    }

    myid = omp_get_thread_num();
    printf("Sequential part 2, myid = %d\n", myid);

    return 0;
}