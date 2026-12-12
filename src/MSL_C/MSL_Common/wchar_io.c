#include "stdio.h"

int __fwide(FILE *stream, int orientation) {
  return fwide(stream, orientation);
}

int fwide(FILE *stream, int orientation) {}
