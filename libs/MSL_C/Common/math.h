#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#define FP_NAN
#define FP_INFINITE
#define FP_ZERO
#define FP_NORMAL
#define FP_SUBNORMAL

double __ieee754_acos(double x);
double __ieee754_asin(double x);
double __ieee754_atan2(double y, double x);
double __ieee754_exp(double x);
double __ieee754_fmod(double x, double y);
double __ieee754_log(double x);
double __ieee754_log10(double x);
double __ieee754_pow(double x, double y);
double __ieee754_rem_pio2(double x, double *y);
double __ieee754_sqrt(double x);

int __fpclassifyd(double x);
int __fpclassifyf(float x);
int __signbitd(double x);

double acos(double x);
double asin(double x);
double atan(double x);
double atan2(double y, double x);
double ceil(double x);
double copysign(double x, double y);
double cos(double x);
double exp(double x);
double floor(double x);
double fmax(double x, double y);
double fmod(double x, double y);
double frexp(double value, int *exp);
double ldexp(double x, int exp);
double log(double x);
double log2(double x);
double log10(double x);
double modf(double value, double *iptr);
double nan(const char *tagp);
double pow(double x, double y);
double sin(double x);
double sqrt(double x);
double tan(double x);

#ifdef __cplusplus
};
#endif
