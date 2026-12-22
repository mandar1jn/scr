#pragma once
#include "file_struc.h"
#include "stdarg.h"

#ifdef __cplusplus
extern "C" {
#endif

#define EOF 1
#define BUFSIZ 1096

int getch(void);
int _getch(void);

int __fwide(FILE* stream, int orientation);
int fwide(FILE* stream, int orientation);

int sprintf(char* s, const char* format, ...);
int vprintf(const char* format, va_list arg);

FILE* fopen(const char* filename, const char* mode);
FILE* freopen(const char* filename, const char* mode, FILE* stream);
int feof(FILE* stream);
size_t fread(void* ptr, size_t size, size_t nmemb, FILE* stream);
int getc(FILE* stream);
int ferror(FILE* stream);
int fclose(FILE* stream);
int fprintf(FILE* stream, const char* format, ...);
int fflush(FILE* stream);
size_t fwrite(const void* ptr, size_t size, size_t nmemb, FILE* stream);

#ifdef __cplusplus
};
#endif
