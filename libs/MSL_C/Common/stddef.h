#pragma once

#define NULL ((void*)0x0)

typedef unsigned long int size_t;
typedef long int ptrdiff_t;
#ifndef __cplusplus
typedef unsigned short int wchar_t;
#endif

#define offsetof(type, member_designator) ((size_t)&(((type*)0)->member_designator))
