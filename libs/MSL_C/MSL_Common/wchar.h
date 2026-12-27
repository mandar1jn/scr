#ifndef __MSL_WCHAR_H
#define __MSL_WCHAR_H

#include <file_struc.h>
#include <stddef.h>
#include <time.h>
#include <va_list.h>

typedef struct {
    char placeholder;
} mbstate_t; // TODO: define
#define WCHAR_MIN UNDEFINED
#define WCHAR_MAX UNDEFINED
#define WEOF UNDEFINED
typedef wchar_t wint_t; // TODO: define

#ifndef __cplusplus
#define restrict
#endif

wint_t btowc(int c);
wchar_t fgetwc(FILE* file);
wchar_t* fgetws(wchar_t* s, int n, FILE* file);
wchar_t fputwc(wchar_t c, FILE* file);
int fputws(const wchar_t* s, FILE* file);
int fwprintf(FILE* file, const wchar_t* format, ...);
int fwscanf(FILE* file, const wchar_t* format, ...);
wchar_t getwc(FILE* file);
wchar_t getwchar(void);
int mbrlen(const char* s, size_t n, mbstate_t* ps);
int mbrtowc(wchar_t* pwc, const char* s, size_t n, mbstate_t* ps);
int mbsinit(const mbstate_t* ps);
size_t mbsrtowcs(wchar_t* pwcs, const char** s, size_t n, mbstate_t* ps);
wchar_t putwc(wchar_t c, FILE* file);
wchar_t putwchar(wchar_t c);
int swprintf(wchar_t* S, size_t N, const wchar_t* format, ...);
int swscanf(const wchar_t* s, const wchar_t* format, ...);
int vfwscanf(FILE* file, const wchar_t* format_str, va_list arg);
int __vswscanf(const wchar_t* s, const wchar_t* format, va_list arg);
int vwscanf(const wchar_t* format, va_list arg);
int vfwprintf(FILE* file, const wchar_t* format_str, va_list arg);
int vswprintf(wchar_t* restrict s, size_t n, const wchar_t* restrict format, va_list arg);
int vwprintf(const wchar_t* format, va_list arg);
double watof(wchar_t* str);
int wcrtomb(char* s, wchar_t wchar, mbstate_t* ps);
wchar_t* wcscat(wchar_t* dst, const wchar_t* src);
wchar_t* wcschr(const wchar_t* str, const wchar_t chr);
int wcscmp(const wchar_t* str1, const wchar_t* str2);
int wcscoll(const wchar_t* str1, const wchar_t* str2);
size_t wcscspn(const wchar_t* str, const wchar_t* set);
wchar_t*(wcscpy)(wchar_t * dst, const wchar_t* src);
size_t wcsftime(wchar_t* str, size_t max_size, const wchar_t* format_str, const struct tm* timeptr);
size_t wcslen(const wchar_t* str);
wchar_t* wcsncat(wchar_t* dst, const wchar_t* src, size_t n);
int csncmp(const wchar_t* str1, const wchar_t* str2, size_t n);
wchar_t* wcsncpy(wchar_t* dst, const wchar_t* src, size_t n);
wchar_t* wcspbrk(const wchar_t* str, const wchar_t* set);
wchar_t* wcsrchr(const wchar_t* str, wchar_t chr);
size_t wcsrtombs(char* dst, const wchar_t** src, size_t n, mbstate_t* ps);
size_t wcsspn(const wchar_t* str, const wchar_t* set);
wchar_t* wcsstr(const wchar_t* str, const wchar_t* pat);
double wcstod(wchar_t* str, char** end);
float wcstof(const wchar_t* restrict nptr, wchar_t** restrict endptr);
wchar_t* wcstok(wchar_t* str, const wchar_t* set, wchar_t** ptr);
long int wcstol(const wchar_t* restrict nptr, wchar_t** restrict endptr, int base);
long double wcstold(const wchar_t* restrict nptr, wchar_t** restrict endptr);
long long int wcstoll(const wchar_t* restrict nptr, wchar_t** restrict endptr, int base);
unsigned long int wcstoul(const wchar_t* restrict nptr, wchar_t** restrict endptr, int base);
unsigned long long int wcstoull(const wchar_t* restrict nptr, wchar_t** restrict endptr, int base);
size_t wcsxfrm(wchar_t* str1, const wchar_t* str2, size_t n);
wchar_t* wctime(const time_t* timer);
int wctob(wint_t wc);
void* wmemchr(const void* src, int val, size_t n);
int wmemcmp(const void* src1, const void* src2, size_t n);
void* wmemcpy(void* dst, const void* src, size_t n);
void* wmemmove(void* dst, const void* src, size_t n);
void* wmemset(void* dst, int val, size_t n);
int wprintf(const wchar_t* format, ...);
int wscanf(const wchar_t* format, ...);

#endif
