#ifndef __MSL_STDDEF_H
#define __MSL_STDDEF_H

#include <ansi_parms.h>

#define NULL (0L)
#define offsetof(type, member) ((__std(size_t)) & (((type*)0)->member))

typedef unsigned long int size_t;
typedef long int ptrdiff_t;

#ifndef __cplusplus
typedef unsigned short wchar_t;
#endif

#endif
