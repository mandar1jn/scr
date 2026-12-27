#ifndef __MSL_SETJMP_H
#define __MSL_SETJMP_H

typedef struct {
} jmp_buf;

void longjmp(jmp_buf env, int val);
int setjmp(jmp_buf env);

#endif
