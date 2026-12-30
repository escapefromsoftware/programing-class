#ifndef CCPP_SEARCH_H
#define CCPP_SEARCH_H
#include "../common/common.h"

/* ---------- 探索：戻り値は添字 ---------- */

/* 線形探索。未ソートでも使える。見つからなければ-1。 */
static inline int linear_search_int(const int a[], int n, int value){
    for (int i = 0; i < n; i++){
        if (a[i] == value) return i;
    }
    return -1;
}

/* 以下3つは、昇順ソート済みの配列に使う。 */

/* value以上の値が初めて現れる位置。なければn。 */
static inline int lower_bound_int(const int a[], int n, int value){
    int left = 0, right = n;
    while (left < right){
        int mid = left + (right - left) / 2;
        if (a[mid] < value) left = mid + 1;
        else right = mid;
    }
    return left;
}

/* valueより大きい値が初めて現れる位置。なければn。 */
static inline int upper_bound_int(const int a[], int n, int value){
    int left = 0, right = n;
    while (left < right){
        int mid = left + (right - left) / 2;
        if (a[mid] <= value) left = mid + 1;
        else right = mid;
    }
    return left;
}

/* 一致する最初の位置。見つからなければ-1。 */
static inline int binary_search_int(const int a[], int n, int value){
    int i = lower_bound_int(a, n, value);
    if (i < n && a[i] == value) return i;
    return -1;
}


#endif
