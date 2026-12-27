#ifndef __MSL_ASSERT_H
#define __MSL_ASSERT_H

#ifndef NDEBUG
#define assert(expression) UNIMPLEMENTED
#else
#define assert(expression)
#endif

#endif
