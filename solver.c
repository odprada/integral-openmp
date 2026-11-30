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