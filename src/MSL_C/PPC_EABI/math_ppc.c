#include "math.h"

#include <math.h>

double log2(double x) {
    const double f = 1.442695040888963387;
    return log(x) * f;
}

double nan(const char* tagp) {}
