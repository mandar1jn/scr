#include <stdio.h>

void clearerr(FILE* stream) {
    stream->state.eof = 0;
    stream->state.error = 0;
}
