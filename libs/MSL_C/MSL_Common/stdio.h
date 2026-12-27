#ifndef __MSL_STDIO_H
#define __MSL_STDIO_H

#include <file_struc.h>
#include <stdarg.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define BUFSIZ 1024
#define EOF -1

void clearerr(FILE* stream);
int fclose(FILE* stream);
FILE* fdopen(int fildes, char* mode);
FILE* _fdopen(int fildes, char* mode);
int feof(FILE* stream);
int ferror(FILE* stream);
int fflush(FILE* stream);
int fgetc(FILE* stream);
// int fgetpos(FILE* stream, fpos_t* pos);
char* fgets(char* s, int n, FILE* stream);
FILE* fopen(const char* filename, const char* mode);
int fprintf(FILE* stream, const char* format, ...);
int fputc(int c, FILE* stream);
int fputs(const char* s, FILE* stream);
size_t fread(void* ptr, size_t size, size_t nmemb, FILE* stream);
FILE* freopen(const char* filename, const char* mode, FILE* stream);
int fscanf(FILE* stream, const char* format, ...);
int fseek(FILE* stream, long offset, int whence);
// int fsetpos(FILE* stream, const fpos_t* pos);
long int ftell(FILE* stream);
int fwide(FILE* stream, int orientation);
size_t fwrite(const void* ptr, size_t size, size_t nmemb, FILE* stream);
int getc(FILE* stream);
int getchar(void);
char* gets(char* s);
void perror(const char* s);
int printf(const char* format, ...);
int putc(int c, FILE* stream);
int putchar(int c);
int puts(const char* s);
int remove(const char* filename);
int rename(const char* old, const char* n);
void rewind(FILE* stream);
int scanf(const char* format, ...);
void setbuf(FILE* stream, char* buf);
int setvbuf(FILE* stream, char* buf, int mode, size_t size);
int snprintf(char* s, size_t n, const char* format, ...);
int sprintf(char* s, const char* format, ...);
int sscanf(char* s, const char* format, ...);
FILE* tmpfile(void);
char* tmpnam(char* s);
int ungetc(int c, FILE* stream);
int vfprintf(FILE* stream, const char* format, va_list arg);
int vfscanf(FILE* stream, const char* format, va_list arg);
int vprintf(const char* format, va_list arg);
int vsnprintf(char* s, size_t n, const char* format, va_list arg);
int vsprintf(char* s, const char* format, va_list arg);
int vsscanf(const char* s, const char* format, va_list arg);
FILE* _wfopen(const wchar_t* wfilename, const wchar_t* wmode);
FILE* _wfreopen(const wchar_t* wfilename, const wchar_t* wmode, FILE* stream);
int _wremove(const wchar_t* wfilename);
int _wrename(const char* wold, const wchar_t* wnew);
wchar_t* _wtmpnam(wchar_t* ws);

#ifdef __cplusplus
}
#endif

#endif
