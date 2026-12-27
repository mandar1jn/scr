#ifndef __MSL_TIME_H
#define __MSL_TIME_H

#include <stddef.h>

#define CLOCKS_PER_SECOND UNDEFINED

typedef unsigned long clock_t; // TODO: confirm
typedef long time_t;

struct tm {
    int tm_sec;
    int tm_min;
    int tm_hour;
    int tm_mday;
    int tm_mon;
    int tm_year;
    int tm_wday;
    int tm_yday;
    int tm_isdst;
};

extern char* tzname[2];

char* asctime(const struct tm* timeptr);
char* asctime_r(const struct tm* tm, char* s);
clock_t clock(void);
char* ctime(const time_t* timer);
char* ctime_r(const time_t* timer, char* s);
double difftime(time_t t1, time_t t2);
struct tm* gmtime(const time_t* timer);
struct tm* gmtime_r(const time_t* timer, struct tm* tm);
struct tm* localtime(const time_t* timer);
struct tm* localtime_r(const time_t* timer, struct tm* tm);
time_t mktime(struct tm* timeptr);
size_t strftime(char* s, size_t maxsize, const char* format, const struct tm* timeptr);
time_t time(time_t* timer);
void tzset(void);

#endif
