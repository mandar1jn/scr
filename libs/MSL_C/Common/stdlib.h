#pragma once
#include "wchar.h"

#ifdef __cplusplus
extern "C" {
#endif

int rand(void);
void srand(unsigned int start);

int abs(int i);
long int labs(long int j);

void abort(void);

void exit(int status);

void* realloc(void* ptr, size_t size);

double strtod(const char* nptr, char** endptr);

void free(void* ptr);
void* malloc(size_t size);

int __mbtowc_noconv(wchar_t* pwc, const char* s, size_t n);
int __wctomb_noconv(char* s, wchar_t wchar);

#ifdef __cplusplus
};
#endif
