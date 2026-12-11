#pragma once

#define CHAR_BIT    8

#define CHAR_MAX    127
#define CHAR_MIN    (-CHAR_MAX - 1)

#define SCHAR_MAX   127
#define SCHAR_MIN   (-127 - 1)
#define UCHAR_MAX   ((1U << CHAR_BIT) - 1)

#define SHRT_MAX    32767
#define SHRT_MIN    (-SHRT_MAX - 1)
#define USHRT_MAX   65535U

#define INT_MAX     2147483647
#define INT_MIN     (-INT_MAX - 1)

#define UINT_MAX    4294967295U

#define LONG_MAX    2147483647L
#define LONG_MIN    (-LONG_MAX - 1L)
#define ULONG_MAX   4294967295UL

#define LLONG_MAX   9223372036854775807LL
#define LLONG_MIN   (-LLONG_MAX - 1LL)
#define ULLONG_MAX  18446744073709551615ULL

#define MB_LEN_MAX  1
