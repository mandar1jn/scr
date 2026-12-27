#ifndef __MSL_MATH_H
#define __MSL_MATH_H

#define FP_NAN UNDEFINED
#define FP_INFINITE UNDEFINED
#define FP_ZERO UNDEFINED
#define FP_NORMAL UNDEFINED
#define FP_SUBNORMAL UNDEFINED

double __ieee754_acos(double x);
double __ieee754_asin(double x);
double __ieee754_atan2(double y, double x);
double __ieee754_exp(double x);
double __ieee754_fmod(double x, double y);
double __ieee754_log(double x);
double __ieee754_log10(double x);
double __ieee754_pow(double x, double y);
double __ieee754_sqrt(double x);

int __fpclassify(long double x);
int __fpclassifyd(double x);
int __fpclassifyf(float x);
int isfinite(double x);
int isnan(double x);
int isnormal(double x);
int __signbit(long double x);
int __signbitd(double x);
int __signbitf(float x);
double acos(double x);
float acosf(float);
long double acosl(long double);
double asin(double x);
float asinf(float);
long double asinl(long double);
double atan(double x);
float atanf(float);
long double atanl(long double);
double atan2(double y, double x);
float atan2f(float, float);
long double atan2l(long double, long double);
double ceil(double x);
float ceilf(float);
long double ceill(long double);
double cos(double x);
float cosf(float);
long double cosl(long double);
double cosh(double x);
float coshf(float);
long double coshl(long double);
double exp(double x);
float expf(float);
long double expl(long double);
double fabs(double x);
float fabsf(float);
long double fabsl(long double);
double floor(double x);
float floorf(float);
long double floorl(long double);
double fmod(double x, double y);
float fmodf(float, float);
long double fmodl(long double, long double);
double frexp(double value, int* exp);
float frexpf(float, int*);
long double frexpl(long double, int*);
// int isgreater(x, y);
// int isgreaterless(x, y)
// int isless(x, y);
// int islessequal(x, y);
// int isunordered(x, y);
double ldexp(double x, int exp);
float ldexpf(float, int);
long double ldexpl(long double, int);
double log(double x);
float logf(float);
long double logl(long double);
double log10(double x);
float log10f(float);
long double log10l(long double);
double modf(double value, double* iptr);
float modff(float value, float* iptr);
long double modfl(long double value, long double* iptr);
double pow(double x, double y);
float powf(float, float x);
long double powl(long double, long double x);
double sin(double x);
float sinf(float x);
long double sinl(long double x);
double sinh(double x);
float sinhf(float x);
long double sinhl(long double x);
double sqrt(double x);
float sqrtf(float x);
long double sqrtl(long double x);
double tan(double x);
float tanf(float x);
long double tanl(long double x);
double tanh(double x);
float tanhf(float x);
long double tanhl(long double x);

#define HUGE_VAL UNDEFINED

double acosh(double x);
double asinh(double x);
double atanh(double x);
double cbrt(double x);
float cbrtf(float fx);
long double cbrtl(long double lx);
double copysign(double x, double y);
double erf(double x);
double erfc(double x);
double exp2(double x);
double expm1(double x);
double fdim(double x, double y);
double fma(double x, double y, double z);
float fmaf(float fx, float fy, float fz);
long double fmal(long double lx, long double ly, long double lz);
double fmax(double x, double y);
double fmin(double x, double y);
double gamma(double x);
double hypot(double x, double y);
int ilogb(double x);
int ilogbf(float y);
int ilogbl(long double z);
double lgamma(double x);
double log1p(double x);
double log2(double x);
double logb(double x);
double nan(const char* tagp);
double nearbyint(double x);
// float nextafter(float x, float y);
// double nextafter(double x, double y);
// long double nextafter(long double x, long double y);
double remainder(double x, double y);
double remquo(double x, double y, int* quo);
double rint(double x);
long int rinttol(double x);
double round(double x);
long int roundtol(double round);
double scalb(double x, long int n);
double trunc(double x);

#endif
