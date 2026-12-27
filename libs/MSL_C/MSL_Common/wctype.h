#ifndef __MSL_WCTYPE_H
#define __MSL_WCTYPE_H

#include <stddef.h>

typedef wchar_t wctrans_t; // TODO: find actual type
typedef wchar_t wctype_t; // TODO: find actual type

extern const unsigned short __wctype_mapC[0x100];
extern const wchar_t __wlower_mapC[0x100];
extern const wchar_t __wupper_mapC[0x100];

#endif
