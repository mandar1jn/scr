#include "stdlib.h"

int abs(int i)
{
    int sign = i >> 0x1F;
    return (sign ^ i) - sign;
}

long int labs(long int j)
{
    long int sign = j >> 0x1F;
    return (sign ^ j) - sign;
}
