#ifndef CCPP_ALGORITHM_H
#define CCPP_ALGORITHM_H
#include "../cpp_style/cpp_style.h"
#include "../common/common.h"
static inline void swap(int *a, int *b){ swap_int(a, b); }
static inline int min(int a, int b){ return a < b ? a : b; }
static inline int max(int a, int b){ return a > b ? a : b; }
static inline size_t count(const int *first, const int *last, int value){
    size_t n = 0;
    for (; first != last; first++) if (*first == value) n++;
    return n;
}
static inline void fill(int *first, int *last, int value){
    for (; first != last; first++) *first = value;
}
static inline void iota(int *first, int *last, int value){
    for (; first != last; first++){
        *first = value;
        if (first + 1 != last){
            if (value == INT_MAX) ccpp_fail("iota int overflow");
            value++;
        }
    }
}
static inline long long accumulate(const int *first, const int *last, long long initial){
    for (; first != last; first++){
        if ((*first > 0 && initial > LLONG_MAX - *first) ||
            (*first < 0 && initial < LLONG_MIN - *first)) ccpp_fail("sum overflow");
        initial += *first;
    }
    return initial;
}
static inline int *copy(const int *first, const int *last, int *out){
    for (; first != last; first++, out++) *out = *first;
    return out;
}
static inline void reverse(int *first, int *last){
    while (first != last){
        last--;
        if (first == last) break;
        swap_int(first++, last);
    }
}
static inline bool is_sorted(const int *first, const int *last){
    if (first == last) return true;
    for (const int *p = first + 1; p != last; p++) if (p[-1] > p[0]) return false;
    return true;
}
static inline int *min_element(int *first, int *last){
    if (first == last) return last;
    int *best = first;
    for (int *p = first + 1; p != last; p++) if (*p < *best) best = p;
    return best;
}
static inline int *max_element(int *first, int *last){
    if (first == last) return last;
    int *best = first;
    for (int *p = first + 1; p != last; p++) if (*p > *best) best = p;
    return best;
}
static inline int *unique(int *first, int *last){
    if (first == last) return last;
    int *out = first;
    for (int *p = first + 1; p != last; p++) if (*p != *out) *++out = *p;
    return out + 1;
}
static inline void replace(int *first, int *last, int old_value, int new_value){
    for (; first != last; first++) if (*first == old_value) *first = new_value;
}
/* C stdio already has remove(filename), so this function uses remove_value. */
static inline int *remove_value(int *first, int *last, int value){
    int *out = first;
    for (; first != last; first++) if (*first != value) *out++ = *first;
    return out;
}
static inline void insertion_sort(int *first, int *last){
    if (first == last) return;
    for (int *p = first + 1; p != last; p++){
        int x = *p;
        int *q = p;
        while (q != first && q[-1] > x){ *q = q[-1]; q--; }
        *q = x;
    }
}
static inline void bubble_sort(int *first, int *last){
    while (first != last){
        bool changed = false;
        for (int *p = first + 1; p != last; p++){
            if (p[-1] > p[0]){ swap_int(p - 1, p); changed = true; }
        }
        if (!changed) break;
        last--;
    }
}
static inline void selection_sort(int *first, int *last){
    for (; first != last; first++) swap_int(first, min_element(first, last));
}
/* Counting/bucket sort for nonnegative values in [0, max_value]. */
static inline void bucket_sort(int *first, int *last, int max_value){
    if (max_value < 0) ccpp_fail("negative bucket range");
    size_t n = (size_t)max_value + 1;
    size_t *frequencies = ccpp_allocate(NULL, n, sizeof(size_t));
    memset(frequencies, 0, n * sizeof(size_t));
    for (int *p = first; p != last; p++){
        if (*p < 0 || *p > max_value) ccpp_fail("value outside bucket range");
        frequencies[*p]++;
    }
    int *out = first;
    for (size_t value = 0; value < n; value++)
        for (size_t k = 0; k < frequencies[value]; k++) *out++ = (int)value;
    free(frequencies);
}
static inline void ccpp_merge_sort(int *a, int *tmp, size_t n){
    if (n < 2) return;
    size_t middle = n / 2;
    ccpp_merge_sort(a, tmp, middle);
    ccpp_merge_sort(a + middle, tmp + middle, n - middle);
    size_t i = 0, j = middle, k = 0;
    while (i < middle && j < n) tmp[k++] = a[i] <= a[j] ? a[i++] : a[j++];
    while (i < middle) tmp[k++] = a[i++];
    while (j < n) tmp[k++] = a[j++];
    memcpy(a, tmp, n * sizeof(int));
}
static inline void stable_sort(int *first, int *last){
    if (first == last) return;
    size_t n = (size_t)(last - first);
    if (n < 2) return;
    int *tmp = ccpp_allocate(NULL, n, sizeof(int));
    ccpp_merge_sort(first, tmp, n);
    free(tmp);
}
#endif
