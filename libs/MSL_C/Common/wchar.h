#pragma once
#include "stddef.h"

#ifdef __cplusplus
extern "C" {
#endif

wchar_t *wcschr(const wchar_t *str, const wchar_t chr);
wchar_t *wcscpy(wchar_t *dst, const wchar_t *src);
int wcscmp(const wchar_t *str1, const wchar_t *str2);
size_t wcslen(const wchar_t *str);
wchar_t *wcsncpy(wchar_t *dst, const wchar_t *src, size_t n);

#ifdef __cplusplus
};
#endif
