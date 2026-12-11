#pragma once

#ifdef __cplusplus
extern "C" {
#endif

double __ieee754_log(double x);

double log(double x);

double log2(double x);
double nan(const char *tagp);

#ifdef __cplusplus
};
#endif
