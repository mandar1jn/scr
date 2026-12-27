#ifndef __MSL_STDINT_H
#define __MSL_STDINT_H

#include <limits.h>

typedef signed char int8_t;
typedef short int int16_t;
typedef long int int32_t;
typedef unsigned char uint8_t;
typedef unsigned short int uint16_t;
typedef unsigned long int uint32_t;
typedef long long int64_t;
typedef unsigned long long uint64_t;

typedef signed char int_least8_t;
typedef short int int_least16_t;
typedef long int int_least32_t;
typedef unsigned char uint_least8_t;
typedef unsigned short int uint_least16_t;
typedef unsigned long int uint_least32_t;
typedef long long int_least64_t;
typedef unsigned long long uint_least64_t;

typedef signed char int_fast8_t;
typedef short int int_fast16_t;
typedef long int int_fast32_t;
typedef unsigned char uint_fast8_t;
typedef unsigned short int uint_fast16_t;
typedef unsigned long int uint_fast32_t;
typedef long long int_fast64_t;
typedef unsigned long long uint_fast64_t;

typedef int32_t intptr_t;
typedef uint32_t uintptr_t;

typedef int64_t intmax_t;
typedef uint64_t uintmax_t;

#define INT8_MIN SCHAR_MIN
#define INT16_MIN SHRT_MIN
#define INT32_MIN LONG_MIN
#define INT64_MIN LLONG_MIN

#define INT8_MAX SCHAR_MAX
#define INT16_MAX SHRT_MAX
#define INT32_MAX LONG_MAX
#define INT64_MAX LLONG_MAX

#define UINT8_MAX UCHAR_MAX
#define UINT16_MAX USHRT_MAX
#define UINT32_MAX ULONG_MAX
#define UINT64_MAX ULLONG_MAX

#define INT_LEAST8_MIN SCHAR_MIN
#define INT_LEAST16_MIN SHRT_MIN
#define INT_LEAST32_MIN LONG_MIN
#define INT_LEAST64_MIN LLONG_MIN

#define INT_LEAST8_MAX SCHAR_MAX
#define INT_LEAST16_MAX SHRT_MAX
#define INT_LEAST32_MAX LONG_MAX
#define INT_LEAST64_MAX LLONG_MAX

#define UINT_LEAST8_MAX UCHAR_MAX
#define UINT_LEAST16_MAX USHRT_MAX
#define UINT_LEAST32_MAX ULONG_MAX
#define UINT_LEAST64_MAX ULLONG_MAX

#define INT_FAST8_MIN SCHAR_MIN
#define INT_FAST16_MIN SHRT_MIN
#define INT_FAST32_MIN LONG_MIN
#define INT_FAST64_MIN LLONG_MIN

#define INT_FAST8_MAX SCHAR_MAX
#define INT_FAST16_MAX SHRT_MAX
#define INT_FAST32_MAX LONG_MAX
#define INT_FAST64_MAX LLONG_MAX

#define UINT_FAST8_MAX UCHAR_MAX
#define UINT_FAST16_MAX USHRT_MAX
#define UINT_FAST32_MAX ULONG_MAX
#define UINT_FAST64_MAX ULLONG_MAX

#define INTPTR_MIN LONG_MIN
#define INTPTR_MAX LONG_MAX
#define UINTPTR_MAX ULONG_MAX

#define INTMAX_MIN LLONG_MIN

#define UINTMAX_MAX ULLONG_MAX

#define SIG_ATOMIC_MIN INT_MIN
#define SIG_ATOMIC_MAX INT_MAX

#define INT8_C(value) value
#define INT16_C(value) value
#define INT32_C(value) value##L
#define INT64_C(value) value##LL
#define UINT8_C(value) value##U
#define UINT16_C(value) value##U
#define UINT32_C(value) value##UL
#define UINT64_C(value) value##ULL

#define INTMAX_C(value) value##LL
#define UINTMAX_C value##ULL

#endif
