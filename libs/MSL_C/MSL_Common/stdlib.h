#ifndef __MSL_STDLIB_H
#define __MSL_STDLIB_H

#include <div_t.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define EXIT_FAILURE 1
#define EXIT_SUCCESS 0

int __mbtowc_noconv(wchar_t*, char*, unsigned long);
int __wctomb_noconv(char*, wchar_t);

void abort(void);
int abs(int i);
int atexit(void (*func)(void));
double atof(const char* nptr);
int atoi(const char* nptr);
long int atol(const char* nptr);
long long atoll(const char* nptr);
void* bsearch(const void* key, const void* base, size_t num, size_t size, int (*compare)(const void*, const void*));
void* calloc(size_t nmemb, size_t elemsize);
div_t div(int numer, int denom);
void exit(int status);
void _Exit(int status);
void free(void* ptr);
char* getenv(char* name);
long int labs(long int j);
ldiv_t ldiv(long int numer, long int denom);
long long llabs(long long j);
lldiv_t lldiv(long long numer, long long denom);
void* malloc(size_t size);
int mblen(const char* s, size_t n);
size_t mbstowcs(wchar_t* pwcs, const char* s, size_t n);
int mbtowc(wchar_t* pwc, const char* s, size_t n);
char* _putenv(const char* name);
void qsort(void* base, size_t nmemb, size_t size, int (*compare)(const void*, const void*));
int rand(void);
int rand_r(unsigned int* context);
void* realloc(void* ptr, size_t size);
void srand(unsigned int start);
double strtod(const char* nptr, char** endptr);
float strtof(const char* nptr, char** endptr);
long int strtol(const char* nptr, char** endptr, int base);
long double strtold(const char* nptr, char** endptr);
unsigned long int strtoll(const char* nptr, char** endptr, int base);
unsigned long int strtoul(const char* nptr, char** endptr, int base);
unsigned long int strtoul(const char* nptr, char** endptr, int base);
int system(const char* string);
void* vec_calloc(size_t nmemb, size_t size);
void vec_free(void* ptr);
void* vec_malloc(size_t size);
void* vec_realloc(void* ptr, size_t size);
size_t wcstombs(char* s, const wchar_t* pwcs, size_t n);
int wctomb(char* s, wchar_t wchar);

#ifdef __cplusplus
}
#endif

#endif
