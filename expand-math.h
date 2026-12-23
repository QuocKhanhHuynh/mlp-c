#ifndef EXPAND_MATH_H
#define EXPAND_MATH_H

#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

double randn() {
    double u1, u2;

    do {
        u1 = (double)rand() / RAND_MAX;
    } while (u1 == 0.0);

    u2 = (double)rand() / RAND_MAX;

    return sqrt(-2.0 * log(u1)) * cos(2.0 * PI * u2);
}

double randomNormal(double mean, double stddev) {
    return mean + stddev * randn();
}

#endif
