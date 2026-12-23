
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846

// T?o s? ng?u nhiên theo phân ph?i chu?n N(0, 1)
double randn() {
    double u1, u2;

    // Tránh log(0)
    do {
        u1 = (double)rand() / RAND_MAX;
    } while (u1 == 0.0);

    u2 = (double)rand() / RAND_MAX;

    // Box-Muller Transform
    double z = sqrt(-2.0 * log(u1)) * cos(2.0 * PI * u2);

    return z;
}
