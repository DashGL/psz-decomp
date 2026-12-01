#ifndef PSZ_WEB_STDLIB_H
#define PSZ_WEB_STDLIB_H
#include <stddef.h>
void *malloc(size_t n);
void *calloc(size_t count, size_t sz);
void  free(void *p);
__attribute__((noreturn)) void abort(void);
static inline int abs(int x) { return x < 0 ? -x : x; }
#endif
