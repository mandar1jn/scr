#pragma once
#include "stdarg.h"

struct _FILE {
    unsigned int TODO;
};

typedef struct _FILE FILE;

#ifdef __cplusplus
extern "C" {
#endif

int __fwide(FILE* stream, int orientation);
int fwide(FILE* stream, int orientation);

int sprintf(char* s, const char* format, ...);
int vprintf(const char* format, va_list arg);

#ifdef __cplusplus
};
#endif
