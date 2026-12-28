#include "stdlib.h"

#include <signal.h>
#include <stdlib.h>

int __aborting = 0;
void (*__stdio_exit)(void) = 0;

void abort() {
    raise(SIGABRT);
    __aborting = 1;
    exit(EXIT_FAILURE);
}
