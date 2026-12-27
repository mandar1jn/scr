#ifndef __MSL_SETJMP_H
#define __MSL_SETJMP_H

typedef struct {
    char placeholder;
} jmp_buf; // TODO

void longjmp(jmp_buf env, int val);
int setjmp(jmp_buf env);

#endif
