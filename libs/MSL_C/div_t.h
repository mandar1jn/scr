#ifndef __MSL_DIV_T_H
#define __MSL_DIV_T_H

typedef struct {
  int quot;
  int rem;
} div_t;

typedef struct {
  int quot;
  int rem;
} ldiv_t;

typedef struct {
  long long quot;
  long long rem;
} lldiv_t;

#endif
