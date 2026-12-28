#ifndef __MSL_SIGNAL_H
#define __MSL_SIGNAL_H

#define SIGABRT 1
#define SIGBREAK UNDEFINED
#define SIGFPE UNDEFINED
#define SIGILL UNDEFINED
#define SIGINT UNDEFINED
#define SIGSEGV UNDEFINED
#define SIGTERM UNDEFINED

#define SIG_IGN UNDEFINED
#define SIG_DFL UNDEFINED
#define SIG_ERR UNDEFINED

typedef void (*sig_func)(int sig);

int raise(int sig);

#endif
