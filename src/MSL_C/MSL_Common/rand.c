#include "stdlib.h"

static unsigned int random_next = 1;

int rand(void)
{
    unsigned int res = random_next * 0x41c64e6d + 0x3039;
    random_next = res;
    return (res >> 0x10) & 0x7fff;
}

void srand(unsigned int start)
{
    random_next = start;
}
