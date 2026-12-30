#ifndef CCPP_COMMON_H
#define CCPP_COMMON_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

static inline void ccpp_fail(const char *message){
    fprintf(stderr, "C(Cpp): %s\n", message);
    abort();
}
static inline size_t ccpp_add(size_t a, size_t b){
    if (a > SIZE_MAX - b) ccpp_fail("size overflow");
    return a + b;
}
static inline void *ccpp_allocate(void *p, size_t count, size_t item_size){
    if (count == 0 || item_size == 0 || count > SIZE_MAX / item_size)
        ccpp_fail("invalid allocation size");
    void *next = realloc(p, count * item_size);
    if (!next) ccpp_fail("out of memory");
    return next;
}
static inline size_t ccpp_capacity(size_t old, size_t need, size_t item_size){
    size_t limit = SIZE_MAX / item_size;
    if (need > limit) ccpp_fail("capacity overflow");
    size_t next = old ? old : (limit < 8 ? limit : 8);
    while (next < need){
        if (next > limit / 2){ next = need; break; }
        next *= 2;
    }
    return next;
}
#endif
