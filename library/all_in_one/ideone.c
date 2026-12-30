/* Generated from c_cpp.h and examples/c_cpp_demo.c. */
#ifndef CCPP_ALL_H
#define CCPP_ALL_H
#ifndef CCPP_ALGORITHM_H
#define CCPP_ALGORITHM_H
#ifndef CCPP_CPP_STYLE_H
#define CCPP_CPP_STYLE_H
#ifndef CCPP_HEAP_H
#define CCPP_HEAP_H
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


#ifndef HEAP_CAPACITY
#define HEAP_CAPACITY 100000
#endif

/* キューごとに配列と要素数を持つ。 */
typedef struct {
    int data[HEAP_CAPACITY + 1];
    int count;
} PriorityQueueStorage;

static PriorityQueueStorage default_heap;

static inline void swap_int(int *a, int *b){
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

/* ---------- 共通のヒープ操作：対象キューを引数で受け取る ---------- */

static inline int storage_push_order(PriorityQueueStorage *queue, int value, bool min_heap){
    if (queue->count == HEAP_CAPACITY) return 0;
    int i = ++queue->count;
    queue->data[i] = value;
    while (i > 1){
        int parent = i / 2;
        if (min_heap ? queue->data[parent] <= queue->data[i] : queue->data[parent] >= queue->data[i]) break;
        swap_int(&queue->data[parent], &queue->data[i]);
        i = parent;
    }
    return 1;
}

static inline int storage_top(const PriorityQueueStorage *queue, int *out){
    if (queue->count == 0) return 0;
    *out = queue->data[1];
    return 1;
}

static inline int storage_pop_order(PriorityQueueStorage *queue, int *out, bool min_heap){
    if (queue->count == 0) return 0;
    *out = queue->data[1];
    queue->data[1] = queue->data[queue->count--];
    int i = 1;
    while (2 * i <= queue->count){
        int child = 2 * i;
        int right = child + 1;
        if (right <= queue->count && (min_heap ? queue->data[right] < queue->data[child] : queue->data[right] > queue->data[child])){
            child = right;
        }
        if (min_heap ? queue->data[i] <= queue->data[child] : queue->data[i] >= queue->data[child]) break;
        swap_int(&queue->data[i], &queue->data[child]);
        i = child;
    }
    return 1;
}

static inline int storage_push(PriorityQueueStorage *queue, int value){
    return storage_push_order(queue, value, false);
}
static inline int storage_pop(PriorityQueueStorage *queue, int *out){
    return storage_pop_order(queue, out, false);
}

/* 以前の関数は、既定のpqに対する操作として使える。 */
static inline void heap_init(void){ default_heap.count = 0; }
static inline int heap_size(void){ return default_heap.count; }
static inline int heap_empty(void){ return default_heap.count == 0; }
static inline int heap_push(int value){ return storage_push(&default_heap, value); }
static inline int heap_top(int *out){ return storage_top(&default_heap, out); }
static inline int heap_pop(int *out){ return storage_pop(&default_heap, out); }


#endif

#ifndef CCPP_SORT_H
#define CCPP_SORT_H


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

#ifndef CCPP_SEARCH_H
#define CCPP_SEARCH_H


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

#ifndef CCPP_MATH_H
#define CCPP_MATH_H


/* ---------- 最大公約数・最小公倍数 ---------- */

/* 引数は0以上のint。gcd_int(0, 0)は0とする。 */
static inline int gcd_int(int a, int b){
    while (b != 0){
        int remainder = a % b;
        a = b;
        b = remainder;
    }
    return a;
}

/* 引数は0以上のint。結果はlong longで返す。 */
static inline long long lcm_int(int a, int b){
    if (a == 0 || b == 0) return 0;
    return (long long)(a / gcd_int(a, b)) * b;
}



#endif


/* ---------- C++に近い名前・戻り値の版 ---------- */

/* ドットなしの関数は、既定のpqを操作する。 */
static inline void clear(void){ heap_init(); }
static inline bool empty(void){ return heap_empty() != 0; }
static inline size_t size(void){ return (size_t)heap_size(); }

static inline void heap_error(const char *message){
    fprintf(stderr, "%s\n", message);
    abort();
}

static inline void push(int value){
    if (!heap_push(value)) heap_error("push: heap is full");
}

static inline int top(void){
    int value;
    if (!heap_top(&value)) heap_error("top: heap is empty");
    return value;
}

/* C++と同じく、pop()は値を返さず削除だけする。 */
static inline void pop(void){
    int value;
    if (!heap_pop(&value)) heap_error("pop: heap is empty");
}

/* Cの構造体と関数ポインタで、pq.push(x)と書けるようにする。
 * pqは既定のキュー。追加のキューはPRIORITY_QUEUE(name)で宣言する。
 * 関数表をコピーしても独立したキューにはならない。
 */
typedef struct {
    void (*push)(int);
    int (*top)(void);
    void (*pop)(void);
    size_t (*size)(void);
    bool (*empty)(void);
    void (*clear)(void);
} PriorityQueue;

static const PriorityQueue pq = {
    .push = push,
    .top = top,
    .pop = pop,
    .size = size,
    .empty = empty,
    .clear = clear
};

/* mainの外で PRIORITY_QUEUE(pq2); のように宣言する。
 * キュー専用の保存領域と、そのキューに結びついた関数を生成する。
 * 名前は一意にする。キューごとにHEAP_CAPACITY個分の配列を確保する。
 */
#define PRIORITY_QUEUE(name) \
    static PriorityQueueStorage name##_storage; \
    static void name##_push(int value){ \
        if (!storage_push(&name##_storage, value)) \
            heap_error("push: heap is full"); \
    } \
    static int name##_top(void){ \
        int value; \
        if (!storage_top(&name##_storage, &value)) \
            heap_error("top: heap is empty"); \
        return value; \
    } \
    static void name##_pop(void){ \
        int value; \
        if (!storage_pop(&name##_storage, &value)) \
            heap_error("pop: heap is empty"); \
    } \
    static size_t name##_size(void){ \
        return (size_t)name##_storage.count; \
    } \
    static bool name##_empty(void){ return name##_storage.count == 0; } \
    static void name##_clear(void){ name##_storage.count = 0; } \
    static const PriorityQueue name = { \
        .push = name##_push, .top = name##_top, .pop = name##_pop, \
        .size = name##_size, .empty = name##_empty, .clear = name##_clear \
    }

/* 最小値が先頭になる版。mainの外で宣言する。 */
#define PRIORITY_QUEUE_MIN(name) \
    static PriorityQueueStorage name##_storage; \
    static void name##_push(int value){ \
        if (!storage_push_order(&name##_storage, value, true)) \
            heap_error("push: heap is full"); \
    } \
    static int name##_top(void){ \
        int value; \
        if (!storage_top(&name##_storage, &value)) \
            heap_error("top: heap is empty"); \
        return value; \
    } \
    static void name##_pop(void){ \
        int value; \
        if (!storage_pop_order(&name##_storage, &value, true)) \
            heap_error("pop: heap is empty"); \
    } \
    static size_t name##_size(void){ \
        return (size_t)name##_storage.count; \
    } \
    static bool name##_empty(void){ return name##_storage.count == 0; } \
    static void name##_clear(void){ name##_storage.count = 0; } \
    static const PriorityQueue name = { \
        .push = name##_push, .top = name##_top, .pop = name##_pop, \
        .size = name##_size, .empty = name##_empty, .clear = name##_clear \
    }

/* [first, last)：lastの位置の要素は含めない。 */
static inline void sort(int *first, int *last){
    if (first == last) return;
    qsort(first, (size_t)(last - first), sizeof(*first), compare_int_asc);
}

static inline void sort_desc(int *first, int *last){
    if (first == last) return;
    qsort(first, (size_t)(last - first), sizeof(*first), compare_int_desc);
}

/* 見つからなければlastを返す。未ソートでも使える。 */
static inline int *find(int *first, int *last, int value){
    while (first != last && *first != value) first++;
    return first;
}

/* 以下3つは昇順ソート済みの範囲に使う。 */
static inline int *lower_bound(int *first, int *last, int value){
    while (first != last){
        int *mid = first + (last - first) / 2;
        if (*mid < value) first = mid + 1;
        else last = mid;
    }
    return first;
}

static inline int *upper_bound(int *first, int *last, int value){
    while (first != last){
        int *mid = first + (last - first) / 2;
        if (*mid <= value) first = mid + 1;
        else last = mid;
    }
    return first;
}

/* C++のbinary_searchと同じく、存在するならtrueを返す。 */
static inline bool binary_search(int *first, int *last, int value){
    int *position = lower_bound(first, last, value);
    return position != last && *position == value;
}

/* 引数は0以上のint。 */
static inline int gcd(int a, int b){ return gcd_int(a, b); }
static inline long long lcm(int a, int b){ return lcm_int(a, b); }


#endif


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

#ifndef CCPP_VECTOR_H
#define CCPP_VECTOR_H


typedef struct { int *data; size_t size, capacity; int zero; } CCppVectorState;
static inline int *ccpp_vec_data(CCppVectorState *v){
    return v->data ? v->data : &v->zero;
}
static inline void ccpp_vec_reserve(CCppVectorState *v, size_t need){
    if (need <= v->capacity) return;
    size_t cap = ccpp_capacity(v->capacity, need, sizeof(int));
    v->data = ccpp_allocate(v->data, cap, sizeof(int));
    v->capacity = cap;
}
static inline void ccpp_vec_push(CCppVectorState *v, int x){
    ccpp_vec_reserve(v, ccpp_add(v->size, 1));
    v->data[v->size++] = x;
}
static inline void ccpp_vec_pop(CCppVectorState *v){
    if (!v->size) ccpp_fail("pop_back on empty vector");
    v->size--;
}
static inline int ccpp_vec_at(const CCppVectorState *v, size_t index){
    if (index >= v->size) ccpp_fail("vector index out of range");
    return v->data[index];
}
static inline void ccpp_vec_set(CCppVectorState *v, size_t index, int x){
    if (index >= v->size) ccpp_fail("vector index out of range");
    v->data[index] = x;
}
static inline void ccpp_vec_resize(CCppVectorState *v, size_t size, int value){
    ccpp_vec_reserve(v, size);
    for (size_t i = v->size; i < size; i++) v->data[i] = value;
    v->size = size;
}
static inline void ccpp_vec_assign(CCppVectorState *v, size_t size, int value){
    ccpp_vec_reserve(v, size);
    for (size_t i = 0; i < size; i++) v->data[i] = value;
    v->size = size;
}
static inline void ccpp_vec_insert(CCppVectorState *v, size_t index, int value){
    if (index > v->size) ccpp_fail("vector insert out of range");
    ccpp_vec_reserve(v, ccpp_add(v->size, 1));
    memmove(v->data + index + 1, v->data + index, (v->size - index) * sizeof(int));
    v->data[index] = value;
    v->size++;
}
static inline void ccpp_vec_erase(CCppVectorState *v, size_t index){
    if (index >= v->size) ccpp_fail("vector erase out of range");
    memmove(v->data + index, v->data + index + 1, (v->size - index - 1) * sizeof(int));
    v->size--;
}
static inline void ccpp_vec_destroy(CCppVectorState *v){
    free(v->data);
    *v = (CCppVectorState){0};
}
/* Generated facade follows. */

typedef struct {
    void (*push_back)(int x);
    void (*pop_back)(void);
    int (*at)(size_t i);
    void (*set)(size_t i, int x);
    int (*front)(void);
    int (*back)(void);
    size_t (*size)(void);
    size_t (*capacity)(void);
    bool (*empty)(void);
    void (*clear)(void);
    void (*reserve)(size_t n);
    void (*resize)(size_t n, int value);
    void (*assign)(size_t n, int value);
    void (*insert)(size_t i, int x);
    void (*erase)(size_t i);
    int * (*data)(void);
    int * (*begin)(void);
    int * (*end)(void);
    void (*destroy)(void);
} CVector;

#define VECTOR(name) \
    static CCppVectorState name##_state; \
    static inline void name##_push_back(int x){ ccpp_vec_push(&name##_state, x); } \
    static inline void name##_pop_back(void){ ccpp_vec_pop(&name##_state); } \
    static inline int name##_at(size_t i){ return ccpp_vec_at(&name##_state, i); } \
    static inline void name##_set(size_t i, int x){ ccpp_vec_set(&name##_state, i, x); } \
    static inline int name##_front(void){ return ccpp_vec_at(&name##_state, 0); } \
    static inline int name##_back(void){ return ccpp_vec_at(&name##_state, name##_state.size - 1); } \
    static inline size_t name##_size(void){ return name##_state.size; } \
    static inline size_t name##_capacity(void){ return name##_state.capacity; } \
    static inline bool name##_empty(void){ return name##_state.size == 0; } \
    static inline void name##_clear(void){ name##_state.size = 0; } \
    static inline void name##_reserve(size_t n){ ccpp_vec_reserve(&name##_state, n); } \
    static inline void name##_resize(size_t n, int value){ ccpp_vec_resize(&name##_state, n, value); } \
    static inline void name##_assign(size_t n, int value){ ccpp_vec_assign(&name##_state, n, value); } \
    static inline void name##_insert(size_t i, int x){ ccpp_vec_insert(&name##_state, i, x); } \
    static inline void name##_erase(size_t i){ ccpp_vec_erase(&name##_state, i); } \
    static inline int * name##_data(void){ return ccpp_vec_data(&name##_state); } \
    static inline int * name##_begin(void){ return ccpp_vec_data(&name##_state); } \
    static inline int * name##_end(void){ return ccpp_vec_data(&name##_state) + name##_state.size; } \
    static inline void name##_destroy(void){ ccpp_vec_destroy(&name##_state); } \
    static const CVector name = { \
        .push_back = name##_push_back, \
        .pop_back = name##_pop_back, \
        .at = name##_at, \
        .set = name##_set, \
        .front = name##_front, \
        .back = name##_back, \
        .size = name##_size, \
        .capacity = name##_capacity, \
        .empty = name##_empty, \
        .clear = name##_clear, \
        .reserve = name##_reserve, \
        .resize = name##_resize, \
        .assign = name##_assign, \
        .insert = name##_insert, \
        .erase = name##_erase, \
        .data = name##_data, \
        .begin = name##_begin, \
        .end = name##_end, \
        .destroy = name##_destroy, \
    }


#define VECTOR_OF(T, name) \
    typedef struct { T *data; size_t size, capacity; T zero; } name##_State; \
    static name##_State name##_state; \
    typedef struct { \
        void (*reserve)(size_t n); \
        void (*push_back)(T x); \
        void (*pop_back)(void); \
        T (*at)(size_t i); \
        void (*set)(size_t i, T x); \
        T (*front)(void); \
        T (*back)(void); \
        size_t (*size)(void); \
        size_t (*capacity)(void); \
        bool (*empty)(void); \
        void (*clear)(void); \
        void (*resize)(size_t n, T value); \
        void (*assign)(size_t n, T value); \
        void (*insert)(size_t i, T x); \
        void (*erase)(size_t i); \
        T * (*data)(void); \
        T * (*begin)(void); \
        T * (*end)(void); \
        void (*destroy)(void); \
    } name##_Vector; \
    static inline void name##_reserve(size_t n){ if (n > name##_state.capacity){ size_t cap = ccpp_capacity(name##_state.capacity, n, sizeof(T)); name##_state.data = ccpp_allocate(name##_state.data, cap, sizeof(T)); name##_state.capacity = cap; } } \
    static inline void name##_push_back(T x){ name##_reserve(ccpp_add(name##_state.size, 1)); name##_state.data[name##_state.size++] = x; } \
    static inline void name##_pop_back(void){ if (!name##_state.size) ccpp_fail("pop_back on empty vector"); name##_state.size--; } \
    static inline T name##_at(size_t i){ if (i >= name##_state.size) ccpp_fail("vector index out of range"); return name##_state.data[i]; } \
    static inline void name##_set(size_t i, T x){ if (i >= name##_state.size) ccpp_fail("vector index out of range"); name##_state.data[i] = x; } \
    static inline T name##_front(void){ return name##_at(0); } \
    static inline T name##_back(void){ return name##_at(name##_state.size - 1); } \
    static inline size_t name##_size(void){ return name##_state.size; } \
    static inline size_t name##_capacity(void){ return name##_state.capacity; } \
    static inline bool name##_empty(void){ return name##_state.size == 0; } \
    static inline void name##_clear(void){ name##_state.size = 0; } \
    static inline void name##_resize(size_t n, T value){ name##_reserve(n); for (size_t i = name##_state.size; i < n; i++) name##_state.data[i] = value; name##_state.size = n; } \
    static inline void name##_assign(size_t n, T value){ name##_reserve(n); for (size_t i = 0; i < n; i++) name##_state.data[i] = value; name##_state.size = n; } \
    static inline void name##_insert(size_t i, T x){ if (i > name##_state.size) ccpp_fail("vector insert out of range"); name##_reserve(ccpp_add(name##_state.size, 1)); memmove(name##_state.data + i + 1, name##_state.data + i, (name##_state.size - i) * sizeof(T)); name##_state.data[i] = x; name##_state.size++; } \
    static inline void name##_erase(size_t i){ if (i >= name##_state.size) ccpp_fail("vector erase out of range"); memmove(name##_state.data + i, name##_state.data + i + 1, (name##_state.size - i - 1) * sizeof(T)); name##_state.size--; } \
    static inline T * name##_data(void){ return name##_state.data ? name##_state.data : &name##_state.zero; } \
    static inline T * name##_begin(void){ return name##_data(); } \
    static inline T * name##_end(void){ return name##_data() + name##_state.size; } \
    static inline void name##_destroy(void){ free(name##_state.data); name##_state = (name##_State){0}; } \
    static const name##_Vector name = { \
        .reserve = name##_reserve, \
        .push_back = name##_push_back, \
        .pop_back = name##_pop_back, \
        .at = name##_at, \
        .set = name##_set, \
        .front = name##_front, \
        .back = name##_back, \
        .size = name##_size, \
        .capacity = name##_capacity, \
        .empty = name##_empty, \
        .clear = name##_clear, \
        .resize = name##_resize, \
        .assign = name##_assign, \
        .insert = name##_insert, \
        .erase = name##_erase, \
        .data = name##_data, \
        .begin = name##_begin, \
        .end = name##_end, \
        .destroy = name##_destroy, \
    }

#endif

#ifndef CCPP_STRING_H
#define CCPP_STRING_H

#define CCPP_NPOS SIZE_MAX
typedef struct { char *data; size_t size, capacity; char zero; } CCppStringState;
static inline const char *ccpp_str_data(const CCppStringState *s){ return s->data ? s->data : &s->zero; }
static inline char *ccpp_str_mutable(CCppStringState *s){ return s->data ? s->data : &s->zero; }
static inline void ccpp_str_reserve(CCppStringState *s, size_t need){
    size_t bytes = ccpp_add(need, 1);
    if (bytes <= s->capacity) return;
    size_t cap = ccpp_capacity(s->capacity, bytes, 1);
    s->data = ccpp_allocate(s->data, cap, 1);
    s->capacity = cap;
    s->data[s->size] = '\0';
}
static inline char *ccpp_str_copy(const char *text){
    size_t bytes = ccpp_add(strlen(text), 1);
    char *copy = ccpp_allocate(NULL, bytes, 1);
    memcpy(copy, text, bytes);
    return copy;
}
static inline void ccpp_str_clear(CCppStringState *s){
    s->size = 0;
    if (s->data) s->data[0] = '\0';
}
static inline void ccpp_str_assign(CCppStringState *s, const char *text){
    char *copy = ccpp_str_copy(text); /* self-assignment is safe */
    size_t n = strlen(copy);
    ccpp_str_reserve(s, n);
    memcpy(s->data, copy, n + 1);
    s->size = n;
    free(copy);
}
static inline void ccpp_str_insert(CCppStringState *s, size_t index, const char *text){
    if (index > s->size) ccpp_fail("string insert out of range");
    char *copy = ccpp_str_copy(text); /* self-append/insert is safe */
    size_t n = strlen(copy);
    size_t total = ccpp_add(s->size, n);
    ccpp_str_reserve(s, total);
    memmove(s->data + index + n, s->data + index, s->size - index + 1);
    memcpy(s->data + index, copy, n);
    s->size = total;
    free(copy);
}
static inline void ccpp_str_erase(CCppStringState *s, size_t index, size_t count){
    if (index > s->size) ccpp_fail("string erase out of range");
    if (count > s->size - index) count = s->size - index;
    if (count){
        memmove(s->data + index, s->data + index + count, s->size - index - count + 1);
        s->size -= count;
    }
}
static inline void ccpp_str_replace(CCppStringState *s, size_t index, size_t count, const char *text){
    char *copy = ccpp_str_copy(text);
    ccpp_str_erase(s, index, count);
    ccpp_str_insert(s, index, copy);
    free(copy);
}
static inline void ccpp_str_push(CCppStringState *s, char c){
    if (c == '\0') ccpp_fail("embedded null is not supported");
    ccpp_str_reserve(s, ccpp_add(s->size, 1));
    s->data[s->size++] = c;
    s->data[s->size] = '\0';
}
static inline void ccpp_str_pop(CCppStringState *s){
    if (!s->size) ccpp_fail("pop_back on empty string");
    s->data[--s->size] = '\0';
}
static inline char ccpp_str_at(const CCppStringState *s, size_t index){
    if (index >= s->size) ccpp_fail("string index out of range");
    return s->data[index];
}
static inline void ccpp_str_set(CCppStringState *s, size_t index, char c){
    if (index >= s->size || c == '\0') ccpp_fail("invalid string character/index");
    s->data[index] = c;
}
static inline size_t ccpp_str_find(const CCppStringState *s, const char *needle, size_t start){
    if (start > s->size) return CCPP_NPOS;
    const char *base = ccpp_str_data(s);
    const char *found = strstr(base + start, needle);
    return found ? (size_t)(found - base) : CCPP_NPOS;
}
static inline char *ccpp_str_substr(const CCppStringState *s, size_t index, size_t count){
    if (index > s->size) ccpp_fail("substr out of range");
    if (count > s->size - index) count = s->size - index;
    char *result = ccpp_allocate(NULL, ccpp_add(count, 1), 1);
    memcpy(result, ccpp_str_data(s) + index, count);
    result[count] = '\0';
    return result; /* caller must free() */
}
static inline void ccpp_str_upper(CCppStringState *s){
    for (size_t i = 0; i < s->size; i++)
        if (s->data[i] >= 'a' && s->data[i] <= 'z') s->data[i] = (char)(s->data[i] - 'a' + 'A');
}
static inline void ccpp_str_lower(CCppStringState *s){
    for (size_t i = 0; i < s->size; i++)
        if (s->data[i] >= 'A' && s->data[i] <= 'Z') s->data[i] = (char)(s->data[i] - 'A' + 'a');
}
static inline bool ccpp_str_palindrome(const CCppStringState *s){
    const char *text = ccpp_str_data(s);
    for (size_t i = 0; i < s->size / 2; i++)
        if (text[i] != text[s->size - 1 - i]) return false;
    return true;
}
static inline unsigned char ccpp_ascii_lower(unsigned char c){
    return c >= 'A' && c <= 'Z' ? (unsigned char)(c - 'A' + 'a') : c;
}
static inline bool ccpp_str_equal_ignore_case(const CCppStringState *s, const char *other){
    const unsigned char *a = (const unsigned char *)ccpp_str_data(s);
    const unsigned char *b = (const unsigned char *)other;
    while (*a && *b){
        if (ccpp_ascii_lower(*a++) != ccpp_ascii_lower(*b++)) return false;
    }
    return *a == *b;
}
static inline void ccpp_str_reverse(CCppStringState *s){
    for (size_t i = 0; i < s->size / 2; i++){
        char c = s->data[i];
        s->data[i] = s->data[s->size - 1 - i];
        s->data[s->size - 1 - i] = c;
    }
}
static inline void ccpp_str_destroy(CCppStringState *s){
    free(s->data);
    *s = (CCppStringState){0};
}
/* Generated facade follows. */

typedef struct {
    void (*assign)(const char *s);
    void (*append)(const char *s);
    void (*push_back)(char c);
    void (*pop_back)(void);
    char (*at)(size_t i);
    void (*set)(size_t i, char c);
    size_t (*size)(void);
    size_t (*length)(void);
    bool (*empty)(void);
    const char * (*c_str)(void);
    char * (*data)(void);
    char * (*begin)(void);
    char * (*end)(void);
    int (*compare)(const char *s);
    size_t (*find)(const char *s);
    size_t (*find_from)(const char *s, size_t pos);
    void (*insert)(size_t pos, const char *s);
    void (*erase)(size_t pos, size_t n);
    void (*replace)(size_t pos, size_t n, const char *s);
    char * (*substr)(size_t pos, size_t n);
    void (*to_upper)(void);
    void (*to_lower)(void);
    bool (*is_palindrome)(void);
    bool (*equals_ignore_case)(const char *s);
    void (*reverse)(void);
    void (*clear)(void);
    void (*destroy)(void);
} CString;

#define STRING(name) \
    static CCppStringState name##_state; \
    static inline void name##_assign(const char *s){ ccpp_str_assign(&name##_state, s); } \
    static inline void name##_append(const char *s){ ccpp_str_insert(&name##_state, name##_state.size, s); } \
    static inline void name##_push_back(char c){ ccpp_str_push(&name##_state, c); } \
    static inline void name##_pop_back(void){ ccpp_str_pop(&name##_state); } \
    static inline char name##_at(size_t i){ return ccpp_str_at(&name##_state, i); } \
    static inline void name##_set(size_t i, char c){ ccpp_str_set(&name##_state, i, c); } \
    static inline size_t name##_size(void){ return name##_state.size; } \
    static inline size_t name##_length(void){ return name##_state.size; } \
    static inline bool name##_empty(void){ return name##_state.size == 0; } \
    static inline const char * name##_c_str(void){ return ccpp_str_data(&name##_state); } \
    static inline char * name##_data(void){ return ccpp_str_mutable(&name##_state); } \
    static inline char * name##_begin(void){ return ccpp_str_mutable(&name##_state); } \
    static inline char * name##_end(void){ return ccpp_str_mutable(&name##_state) + name##_state.size; } \
    static inline int name##_compare(const char *s){ return strcmp(ccpp_str_data(&name##_state), s); } \
    static inline size_t name##_find(const char *s){ return ccpp_str_find(&name##_state, s, 0); } \
    static inline size_t name##_find_from(const char *s, size_t pos){ return ccpp_str_find(&name##_state, s, pos); } \
    static inline void name##_insert(size_t pos, const char *s){ ccpp_str_insert(&name##_state, pos, s); } \
    static inline void name##_erase(size_t pos, size_t n){ ccpp_str_erase(&name##_state, pos, n); } \
    static inline void name##_replace(size_t pos, size_t n, const char *s){ ccpp_str_replace(&name##_state, pos, n, s); } \
    static inline char * name##_substr(size_t pos, size_t n){ return ccpp_str_substr(&name##_state, pos, n); } \
    static inline void name##_to_upper(void){ ccpp_str_upper(&name##_state); } \
    static inline void name##_to_lower(void){ ccpp_str_lower(&name##_state); } \
    static inline bool name##_is_palindrome(void){ return ccpp_str_palindrome(&name##_state); } \
    static inline bool name##_equals_ignore_case(const char *s){ return ccpp_str_equal_ignore_case(&name##_state, s); } \
    static inline void name##_reverse(void){ ccpp_str_reverse(&name##_state); } \
    static inline void name##_clear(void){ ccpp_str_clear(&name##_state); } \
    static inline void name##_destroy(void){ ccpp_str_destroy(&name##_state); } \
    static const CString name = { \
        .assign = name##_assign, \
        .append = name##_append, \
        .push_back = name##_push_back, \
        .pop_back = name##_pop_back, \
        .at = name##_at, \
        .set = name##_set, \
        .size = name##_size, \
        .length = name##_length, \
        .empty = name##_empty, \
        .c_str = name##_c_str, \
        .data = name##_data, \
        .begin = name##_begin, \
        .end = name##_end, \
        .compare = name##_compare, \
        .find = name##_find, \
        .find_from = name##_find_from, \
        .insert = name##_insert, \
        .erase = name##_erase, \
        .replace = name##_replace, \
        .substr = name##_substr, \
        .to_upper = name##_to_upper, \
        .to_lower = name##_to_lower, \
        .is_palindrome = name##_is_palindrome, \
        .equals_ignore_case = name##_equals_ignore_case, \
        .reverse = name##_reverse, \
        .clear = name##_clear, \
        .destroy = name##_destroy, \
    }

#endif

#ifndef CCPP_STACK_H
#define CCPP_STACK_H


typedef struct {
    void (*push)(int x);
    void (*pop)(void);
    int (*top)(void);
    size_t (*size)(void);
    bool (*empty)(void);
    void (*clear)(void);
    void (*destroy)(void);
} CStack;

#define STACK(name) \
    static CCppVectorState name##_state; \
    static inline void name##_push(int x){ ccpp_vec_push(&name##_state, x); } \
    static inline void name##_pop(void){ ccpp_vec_pop(&name##_state); } \
    static inline int name##_top(void){ return ccpp_vec_at(&name##_state, name##_state.size - 1); } \
    static inline size_t name##_size(void){ return name##_state.size; } \
    static inline bool name##_empty(void){ return name##_state.size == 0; } \
    static inline void name##_clear(void){ name##_state.size = 0; } \
    static inline void name##_destroy(void){ ccpp_vec_destroy(&name##_state); } \
    static const CStack name = { \
        .push = name##_push, \
        .pop = name##_pop, \
        .top = name##_top, \
        .size = name##_size, \
        .empty = name##_empty, \
        .clear = name##_clear, \
        .destroy = name##_destroy, \
    }

#endif

#ifndef CCPP_QUEUE_H
#define CCPP_QUEUE_H

typedef struct { int *data; size_t size, capacity, head; } CCppQueueState;
static inline void ccpp_queue_push(CCppQueueState *q, int x){
    if (q->size == q->capacity){
        size_t cap = ccpp_capacity(q->capacity, ccpp_add(q->size, 1), sizeof(int));
        int *data = ccpp_allocate(NULL, cap, sizeof(int));
        for (size_t i = 0; i < q->size; i++) data[i] = q->data[(q->head + i) % q->capacity];
        free(q->data);
        q->data = data;
        q->capacity = cap;
        q->head = 0;
    }
    q->data[(q->head + q->size) % q->capacity] = x;
    q->size++;
}
static inline int ccpp_queue_front(const CCppQueueState *q){
    if (!q->size) ccpp_fail("front on empty queue");
    return q->data[q->head];
}
static inline int ccpp_queue_back(const CCppQueueState *q){
    if (!q->size) ccpp_fail("back on empty queue");
    return q->data[(q->head + q->size - 1) % q->capacity];
}
static inline void ccpp_queue_pop(CCppQueueState *q){
    if (!q->size) ccpp_fail("pop on empty queue");
    q->head = (q->head + 1) % q->capacity;
    q->size--;
    if (!q->size) q->head = 0;
}
static inline void ccpp_queue_clear(CCppQueueState *q){ q->size = q->head = 0; }
static inline void ccpp_queue_destroy(CCppQueueState *q){
    free(q->data);
    *q = (CCppQueueState){0};
}
/* Generated facade follows. */

typedef struct {
    void (*push)(int x);
    void (*pop)(void);
    int (*front)(void);
    int (*back)(void);
    size_t (*size)(void);
    bool (*empty)(void);
    void (*clear)(void);
    void (*destroy)(void);
} CQueue;

#define QUEUE(name) \
    static CCppQueueState name##_state; \
    static inline void name##_push(int x){ ccpp_queue_push(&name##_state, x); } \
    static inline void name##_pop(void){ ccpp_queue_pop(&name##_state); } \
    static inline int name##_front(void){ return ccpp_queue_front(&name##_state); } \
    static inline int name##_back(void){ return ccpp_queue_back(&name##_state); } \
    static inline size_t name##_size(void){ return name##_state.size; } \
    static inline bool name##_empty(void){ return name##_state.size == 0; } \
    static inline void name##_clear(void){ ccpp_queue_clear(&name##_state); } \
    static inline void name##_destroy(void){ ccpp_queue_destroy(&name##_state); } \
    static const CQueue name = { \
        .push = name##_push, \
        .pop = name##_pop, \
        .front = name##_front, \
        .back = name##_back, \
        .size = name##_size, \
        .empty = name##_empty, \
        .clear = name##_clear, \
        .destroy = name##_destroy, \
    }

#endif

#ifndef CCPP_LIST_H
#define CCPP_LIST_H

typedef struct CCppListNode {
    int value;
    struct CCppListNode *prev, *next;
} CCppListNode;
typedef struct { CCppListNode *head, *tail; size_t size; } CCppListState;
static inline CCppListNode *ccpp_list_insert(CCppListState *s, CCppListNode *position, int value){
    CCppListNode *node = ccpp_allocate(NULL, 1, sizeof(*node));
    node->value = value;
    node->next = position;
    node->prev = position ? position->prev : s->tail;
    if (node->prev) node->prev->next = node;
    else s->head = node;
    if (position) position->prev = node;
    else s->tail = node;
    s->size++;
    return node;
}
static inline CCppListNode *ccpp_list_erase(CCppListState *s, CCppListNode *node){
    if (!node) ccpp_fail("erase of list end");
    CCppListNode *next = node->next;
    if (node->prev) node->prev->next = next;
    else s->head = next;
    if (next) next->prev = node->prev;
    else s->tail = node->prev;
    free(node);
    s->size--;
    return next;
}
static inline int ccpp_list_front(const CCppListState *s){
    if (!s->head) ccpp_fail("front on empty list");
    return s->head->value;
}
static inline int ccpp_list_back(const CCppListState *s){
    if (!s->tail) ccpp_fail("back on empty list");
    return s->tail->value;
}
static inline CCppListNode *ccpp_list_find(const CCppListState *s, int value){
    CCppListNode *node = s->head;
    while (node && node->value != value) node = node->next;
    return node;
}
static inline size_t ccpp_list_remove(CCppListState *s, int value){
    size_t removed = 0;
    CCppListNode *node = s->head;
    while (node){
        if (node->value == value){ node = ccpp_list_erase(s, node); removed++; }
        else node = node->next;
    }
    return removed;
}
static inline void ccpp_list_clear(CCppListState *s){
    CCppListNode *node = s->head;
    while (node){
        CCppListNode *next = node->next;
        free(node);
        node = next;
    }
    *s = (CCppListState){0};
}
static inline void ccpp_list_reverse(CCppListState *s){
    CCppListNode *node = s->head;
    while (node){
        CCppListNode *next = node->next;
        node->next = node->prev;
        node->prev = next;
        node = next;
    }
    CCppListNode *head = s->head;
    s->head = s->tail;
    s->tail = head;
}
/* Generated facade follows. */

typedef struct {
    void (*push_front)(int x);
    void (*push_back)(int x);
    void (*pop_front)(void);
    void (*pop_back)(void);
    int (*front)(void);
    int (*back)(void);
    CCppListNode * (*begin)(void);
    CCppListNode * (*end)(void);
    CCppListNode * (*find)(int x);
    CCppListNode * (*insert)(CCppListNode *p, int x);
    CCppListNode * (*erase)(CCppListNode *p);
    size_t (*remove)(int x);
    size_t (*size)(void);
    bool (*empty)(void);
    void (*reverse)(void);
    void (*clear)(void);
    void (*destroy)(void);
} CList;

#define LIST(name) \
    static CCppListState name##_state; \
    static inline void name##_push_front(int x){ (void)ccpp_list_insert(&name##_state, name##_state.head, x); } \
    static inline void name##_push_back(int x){ (void)ccpp_list_insert(&name##_state, NULL, x); } \
    static inline void name##_pop_front(void){ (void)ccpp_list_erase(&name##_state, name##_state.head); } \
    static inline void name##_pop_back(void){ (void)ccpp_list_erase(&name##_state, name##_state.tail); } \
    static inline int name##_front(void){ return ccpp_list_front(&name##_state); } \
    static inline int name##_back(void){ return ccpp_list_back(&name##_state); } \
    static inline CCppListNode * name##_begin(void){ return name##_state.head; } \
    static inline CCppListNode * name##_end(void){ return NULL; } \
    static inline CCppListNode * name##_find(int x){ return ccpp_list_find(&name##_state, x); } \
    static inline CCppListNode * name##_insert(CCppListNode *p, int x){ return ccpp_list_insert(&name##_state, p, x); } \
    static inline CCppListNode * name##_erase(CCppListNode *p){ return ccpp_list_erase(&name##_state, p); } \
    static inline size_t name##_remove(int x){ return ccpp_list_remove(&name##_state, x); } \
    static inline size_t name##_size(void){ return name##_state.size; } \
    static inline bool name##_empty(void){ return name##_state.size == 0; } \
    static inline void name##_reverse(void){ ccpp_list_reverse(&name##_state); } \
    static inline void name##_clear(void){ ccpp_list_clear(&name##_state); } \
    static inline void name##_destroy(void){ ccpp_list_clear(&name##_state); } \
    static const CList name = { \
        .push_front = name##_push_front, \
        .push_back = name##_push_back, \
        .pop_front = name##_pop_front, \
        .pop_back = name##_pop_back, \
        .front = name##_front, \
        .back = name##_back, \
        .begin = name##_begin, \
        .end = name##_end, \
        .find = name##_find, \
        .insert = name##_insert, \
        .erase = name##_erase, \
        .remove = name##_remove, \
        .size = name##_size, \
        .empty = name##_empty, \
        .reverse = name##_reverse, \
        .clear = name##_clear, \
        .destroy = name##_destroy, \
    }

#endif

#ifndef CCPP_SET_H
#define CCPP_SET_H

/* Learning implementation: unbalanced binary search tree, O(height) operations. */
typedef struct CCppSetNode {
    int value;
    struct CCppSetNode *left, *right, *parent;
} CCppSetNode;
typedef struct { CCppSetNode *root; size_t size; } CCppSetState;
static inline const CCppSetNode *ccpp_set_find(const CCppSetState *s, int value){
    CCppSetNode *n = s->root;
    while (n && n->value != value) n = value < n->value ? n->left : n->right;
    return n;
}
static inline bool ccpp_set_insert(CCppSetState *s, int value){
    CCppSetNode *parent = NULL;
    CCppSetNode **link = &s->root;
    while (*link){
        parent = *link;
        if (value == parent->value) return false;
        link = value < parent->value ? &parent->left : &parent->right;
    }
    CCppSetNode *node = ccpp_allocate(NULL, 1, sizeof(*node));
    *node = (CCppSetNode){.value=value, .parent=parent};
    *link = node;
    s->size++;
    return true;
}
static inline const CCppSetNode *ccpp_set_begin(const CCppSetState *s){
    const CCppSetNode *n = s->root;
    while (n && n->left) n = n->left;
    return n;
}
static inline const CCppSetNode *set_next(const CCppSetNode *n){
    if (!n) return NULL;
    if (n->right){ n = n->right; while (n->left) n = n->left; return n; }
    while (n->parent && n == n->parent->right) n = n->parent;
    return n->parent;
}
static inline const CCppSetNode *ccpp_set_bound(const CCppSetState *s, int value, bool upper){
    const CCppSetNode *n = s->root, *answer = NULL;
    while (n){
        if (n->value > value || (!upper && n->value == value)){
            answer = n;
            n = n->left;
        } else n = n->right;
    }
    return answer;
}
static inline void ccpp_set_transplant(CCppSetState *s, CCppSetNode *old, CCppSetNode *next){
    if (!old->parent) s->root = next;
    else if (old == old->parent->left) old->parent->left = next;
    else old->parent->right = next;
    if (next) next->parent = old->parent;
}
static inline bool ccpp_set_erase(CCppSetState *s, int value){
    CCppSetNode *node = (CCppSetNode *)ccpp_set_find(s, value);
    if (!node) return false;
    if (!node->left) ccpp_set_transplant(s, node, node->right);
    else if (!node->right) ccpp_set_transplant(s, node, node->left);
    else {
        CCppSetNode *next = node->right;
        while (next->left) next = next->left;
        if (next->parent != node){
            ccpp_set_transplant(s, next, next->right);
            next->right = node->right;
            next->right->parent = next;
        }
        ccpp_set_transplant(s, node, next);
        next->left = node->left;
        next->left->parent = next;
    }
    free(node);
    s->size--;
    return true;
}
static inline void ccpp_set_clear(CCppSetState *s){
    CCppSetNode *node = s->root;
    while (node){
        if (node->left){
            CCppSetNode *left = node->left;
            node->left = left->right;
            left->right = node;
            node = left;
        } else {
            CCppSetNode *right = node->right;
            free(node);
            node = right;
        }
    }
    *s = (CCppSetState){0};
}
/* order: 0=preorder, 1=inorder, 2=postorder. No recursive calls. */
static inline void ccpp_set_walk(const CCppSetState *s, int order, void (*visit)(int)){
    const CCppSetNode *node = s->root, *previous = NULL;
    while (node){
        const CCppSetNode *next;
        if (previous == node->parent){
            if (order == 0) visit(node->value);
            if (node->left) next = node->left;
            else {
                if (order == 1) visit(node->value);
                if (node->right) next = node->right;
                else { if (order == 2) visit(node->value); next = node->parent; }
            }
        } else if (previous == node->left){
            if (order == 1) visit(node->value);
            if (node->right) next = node->right;
            else { if (order == 2) visit(node->value); next = node->parent; }
        } else { if (order == 2) visit(node->value); next = node->parent; }
        previous = node;
        node = next;
    }
}
/* Generated facade follows. */

typedef struct {
    bool (*insert)(int x);
    bool (*erase)(int x);
    bool (*contains)(int x);
    size_t (*count)(int x);
    const CCppSetNode * (*find)(int x);
    const CCppSetNode * (*begin)(void);
    const CCppSetNode * (*end)(void);
    const CCppSetNode * (*lower_bound)(int x);
    const CCppSetNode * (*upper_bound)(int x);
    void (*preorder)(void (*visit)(int));
    void (*inorder)(void (*visit)(int));
    void (*postorder)(void (*visit)(int));
    size_t (*size)(void);
    bool (*empty)(void);
    void (*clear)(void);
    void (*destroy)(void);
} CSet;

#define SET(name) \
    static CCppSetState name##_state; \
    static inline bool name##_insert(int x){ return ccpp_set_insert(&name##_state, x); } \
    static inline bool name##_erase(int x){ return ccpp_set_erase(&name##_state, x); } \
    static inline bool name##_contains(int x){ return ccpp_set_find(&name##_state, x) != NULL; } \
    static inline size_t name##_count(int x){ return ccpp_set_find(&name##_state, x) ? 1 : 0; } \
    static inline const CCppSetNode * name##_find(int x){ return ccpp_set_find(&name##_state, x); } \
    static inline const CCppSetNode * name##_begin(void){ return ccpp_set_begin(&name##_state); } \
    static inline const CCppSetNode * name##_end(void){ return NULL; } \
    static inline const CCppSetNode * name##_lower_bound(int x){ return ccpp_set_bound(&name##_state, x, false); } \
    static inline const CCppSetNode * name##_upper_bound(int x){ return ccpp_set_bound(&name##_state, x, true); } \
    static inline void name##_preorder(void (*visit)(int)){ ccpp_set_walk(&name##_state, 0, visit); } \
    static inline void name##_inorder(void (*visit)(int)){ ccpp_set_walk(&name##_state, 1, visit); } \
    static inline void name##_postorder(void (*visit)(int)){ ccpp_set_walk(&name##_state, 2, visit); } \
    static inline size_t name##_size(void){ return name##_state.size; } \
    static inline bool name##_empty(void){ return name##_state.size == 0; } \
    static inline void name##_clear(void){ ccpp_set_clear(&name##_state); } \
    static inline void name##_destroy(void){ ccpp_set_clear(&name##_state); } \
    static const CSet name = { \
        .insert = name##_insert, \
        .erase = name##_erase, \
        .contains = name##_contains, \
        .count = name##_count, \
        .find = name##_find, \
        .begin = name##_begin, \
        .end = name##_end, \
        .lower_bound = name##_lower_bound, \
        .upper_bound = name##_upper_bound, \
        .preorder = name##_preorder, \
        .inorder = name##_inorder, \
        .postorder = name##_postorder, \
        .size = name##_size, \
        .empty = name##_empty, \
        .clear = name##_clear, \
        .destroy = name##_destroy, \
    }

#endif

#ifndef CCPP_MATRIX_H
#define CCPP_MATRIX_H

typedef struct { int *data; size_t rows, cols; } CCppMatrixState;
static inline void ccpp_matrix_resize(CCppMatrixState *m, size_t rows, size_t cols, int fill_value){
    if (cols && rows > SIZE_MAX / cols) ccpp_fail("matrix dimensions overflow");
    size_t count = rows * cols;
    int *next = count ? ccpp_allocate(NULL, count, sizeof(int)) : NULL;
    for (size_t i = 0; i < count; i++) next[i] = fill_value;
    size_t common_rows = rows < m->rows ? rows : m->rows;
    size_t common_cols = cols < m->cols ? cols : m->cols;
    if (common_cols){
        for (size_t i = 0; i < common_rows; i++)
            memcpy(next + i * cols, m->data + i * m->cols, common_cols * sizeof(int));
    }
    free(m->data);
    *m = (CCppMatrixState){next, rows, cols};
}
static inline int *ccpp_matrix_cell(CCppMatrixState *m, size_t row, size_t col){
    if (row >= m->rows || col >= m->cols) ccpp_fail("matrix index out of range");
    return m->data + row * m->cols + col;
}
static inline int *ccpp_matrix_row(CCppMatrixState *m, size_t row){
    if (row >= m->rows) ccpp_fail("matrix row out of range");
    return m->cols ? m->data + row * m->cols : NULL;
}
static inline void ccpp_matrix_destroy(CCppMatrixState *m){
    free(m->data);
    *m = (CCppMatrixState){0};
}
/* Generated facade follows. */

typedef struct {
    void (*resize)(size_t rows, size_t cols, int value);
    int (*at)(size_t row, size_t col);
    void (*set)(size_t row, size_t col, int x);
    int * (*row)(size_t row);
    int * (*data)(void);
    size_t (*rows)(void);
    size_t (*cols)(void);
    size_t (*size)(void);
    bool (*empty)(void);
    void (*clear)(void);
    void (*destroy)(void);
} CMatrix;

#define MATRIX(name) \
    static CCppMatrixState name##_state; \
    static inline void name##_resize(size_t rows, size_t cols, int value){ ccpp_matrix_resize(&name##_state, rows, cols, value); } \
    static inline int name##_at(size_t row, size_t col){ return *ccpp_matrix_cell(&name##_state, row, col); } \
    static inline void name##_set(size_t row, size_t col, int x){ *ccpp_matrix_cell(&name##_state, row, col) = x; } \
    static inline int * name##_row(size_t row){ return ccpp_matrix_row(&name##_state, row); } \
    static inline int * name##_data(void){ return name##_state.data; } \
    static inline size_t name##_rows(void){ return name##_state.rows; } \
    static inline size_t name##_cols(void){ return name##_state.cols; } \
    static inline size_t name##_size(void){ return name##_state.rows * name##_state.cols; } \
    static inline bool name##_empty(void){ return name##_state.rows == 0 || name##_state.cols == 0; } \
    static inline void name##_clear(void){ ccpp_matrix_destroy(&name##_state); } \
    static inline void name##_destroy(void){ ccpp_matrix_destroy(&name##_state); } \
    static const CMatrix name = { \
        .resize = name##_resize, \
        .at = name##_at, \
        .set = name##_set, \
        .row = name##_row, \
        .data = name##_data, \
        .rows = name##_rows, \
        .cols = name##_cols, \
        .size = name##_size, \
        .empty = name##_empty, \
        .clear = name##_clear, \
        .destroy = name##_destroy, \
    }

#endif

#endif


VECTOR(v);
STRING(s);
STACK(st);
QUEUE(q);
LIST(lst);
SET(values);
PRIORITY_QUEUE(other);
PRIORITY_QUEUE_MIN(smallest);

int main(void){
    v.push_back(8); v.push_back(3); v.push_back(5);
    sort(v.begin(), v.end());
    printf("vector:");
    for (int *it = v.begin(); it != v.end(); it++) printf(" %d", *it);
    printf("\n");
    s.assign("Hello"); s.append(" C(Cpp)"); printf("string: %s\n", s.c_str());
    st.push(1); st.push(2); q.push(1); q.push(2);
    printf("stack=%d queue=%d\n", st.top(), q.front());
    lst.push_back(3); lst.push_front(1);
    values.insert(8); values.insert(3); values.insert(8);
    printf("list=%zu set=%zu\n", lst.size(), values.size());
    pq.push(8); other.push(100); smallest.push(8); smallest.push(3);
    printf("pq=%d other=%d min=%d\n", pq.top(), other.top(), smallest.top());
    v.destroy(); s.destroy(); st.destroy(); q.destroy(); lst.destroy(); values.destroy();
    pq.clear(); other.clear(); smallest.clear();
    return 0;
}
