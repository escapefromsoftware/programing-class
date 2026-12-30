#ifndef CCPP_SORT_H
#define CCPP_SORT_H
#include "../common/common.h"

/* ---------- ソート：int配列、元の配列を書き換える ---------- */

static inline int compare_int_asc(const void *p, const void *q){
    int a = *(const int *)p;
    int b = *(const int *)q;
    /* a - b だと、大きな値でオーバーフローするので比較する。 */
    return (a > b) - (a < b);
}

static inline int compare_int_desc(const void *p, const void *q){
    return -compare_int_asc(p, q);
}

static inline void sort_int_asc(int a[], int n){
    if (n > 1) qsort(a, (size_t)n, sizeof(a[0]), compare_int_asc);
}

static inline void sort_int_desc(int a[], int n){
    if (n > 1) qsort(a, (size_t)n, sizeof(a[0]), compare_int_desc);
}


#endif
