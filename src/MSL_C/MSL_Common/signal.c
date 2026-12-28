#include <signal.h>

#include <stdlib.h>

sig_func signal_funcs[7];

int raise(int sig) {
    sig_func func;
    unsigned int idx = sig - 1;

    if (idx > 6) {
        return -1;
    }

    func = signal_funcs[idx];

    if ((unsigned int)func != 1) {
        signal_funcs[idx] = 0;
    }
    if ((unsigned int)func == 1 || ((unsigned int)func == 0 && sig == 1)) {
        return 0;
    }
    if ((unsigned int)func == 0) {
        exit(0);
    }
    func(sig);
    return 0;
}
