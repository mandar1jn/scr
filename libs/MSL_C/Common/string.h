#pragma once
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

void* memcpy(void* dest, const void* source, size_t n);
int memcmp(const void* s1, const void* s2, size_t n);
void* memset(void* dest, int c, size_t n);
char* strchr(const char* s, int c);
char* strerror(int errnum);
char* strstr(const char* s1, const char* s2);
char* strpbrk(const char* s1, const char* s2);
size_t strlen(const char* s);
int strcoll(const char* s1, const char* s2);
int strcmp(const char* s1, const char* s2);
size_t strspn(const char* s1, const char* s2);

#ifdef __cplusplus
};
#endif
