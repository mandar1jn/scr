#pragma once

typedef struct jmp_buf {
    char aaaaaaa[0x100];
}* jmp_buf;

int __setjmp(jmp_buf env);

void longjmp(jmp_buf env, int val);
#define setjmp(env) __setjmp(env)
