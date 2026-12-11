#pragma once

#ifdef __cplusplus
extern "C" {
#endif

int rand(void);
void srand(unsigned int start);

int abs(int i);
long int labs(long int j);

void abort(void);

void exit(int status);

#ifdef __cplusplus
};
#endif
