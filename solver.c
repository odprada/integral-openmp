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
    int p;
    long N = 1000000;
    if (argc > 1){N = atol(argv[1]);}
    if (argc > 2){p = atoi(argv[2]);}
    double dx = 1.0/N;
    double work = 0.0;
    omp_set_num_threads(p);

    #pragma omp parallel

    {
        long segments, remainder;
        long local_N = 0;
        double local_work;
        int num_threads = omp_get_num_threads();
        segments = N / num_threads;
        int myid = omp_get_thread_num();
        remainder = N % num_threads;
        long bounds[num_threads+1];
        bounds[0] = 0;

        for (int k = 0; k < num_threads; k++){
            bounds[k+1] = bounds[k] + segments + (k < remainder ? 1 : 0);
        }
        
        printf("Parallel part, myid = %d\n", myid);

        local_N = bounds[myid+1] - bounds[myid];
        local_work = trapezoid(bounds[myid] * dx, (bounds[myid] + local_N) * dx, local_N, dx);

        #pragma omp critical
            {
                work += local_work;
            }
        }
    return 0;
}