#pragma once

struct _FILE {
  unsigned int TODO;
};

typedef struct _FILE FILE;

#ifdef __cplusplus
extern "C" {
#endif

int __fwide(FILE *stream, int orientation);
int fwide(FILE *stream, int orientation);

#ifdef __cplusplus
};
#endif
