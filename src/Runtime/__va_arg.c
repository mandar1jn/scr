#include <stdarg.h>

void* __va_arg(va_list argp, int type) {
    char* addr;
    char* reg = &(argp->gpr);
    signed int g_reg = argp->gpr;
    signed int maxsize = 8;
    signed int size = 4;
    signed int increment = 1;
    signed int even = 0;
    signed int fpr_offset = 0;
    signed int regsize = 4;

    if (type == arg_ARGREAL) {
        reg = &(argp->fpr);
        g_reg = argp->fpr;
        size = 8;
        fpr_offset = 32;
        regsize = 8;
    }
    if (type == arg_DOUBLEWORD) {
        size = 8;
        maxsize--;
        if (g_reg & 1)
            even = 1;
        increment = 2;
    }
    if (g_reg < maxsize) {
        g_reg += even;
        addr = argp->reg_save_area + fpr_offset + (g_reg * regsize);
        *reg = g_reg + increment;
    } else {
        *reg = 8;
        addr = argp->input_arg_area;
        addr = (char*)(((unsigned int)(addr) + ((size)-1)) & ~((size)-1));
        argp->input_arg_area = addr + size;
    }
    if (type == arg_ARGPOINTER)
        addr = *((char**)addr);

    return addr;
}
