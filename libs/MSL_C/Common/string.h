#pragma once
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

int memcmp(const void* s1, const void* s2, size_t n);
void* memset(void* dest, int c, size_t n);

#ifdef __cplusplus
};
#endif
