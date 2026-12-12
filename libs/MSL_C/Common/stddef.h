#pragma once

#define NULL ((void *)0x0)

typedef unsigned long int size_t;
typedef long int ptrdiff_t;
typedef unsigned short int wchar_t;

#define offsetof(type, member_designator)                                      \
  ((size_t)&(((type *)0)->member_designator))
