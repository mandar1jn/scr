#ifndef __MSL_VA_LIST_H
#define __MSL_VA_LIST_H

typedef struct __va_list_struct {
    char gpr;
    char fpr;
    char reserved[2];
    char* input_arg_area;
    char* reg_save_area;
} va_list[1];

#endif
