/* Generated from cpp_style.h and cpp_style.c. */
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


/* ---------- 使用例：最後のmainを問題に合わせて書き換える ---------- */

#ifndef CPP_STYLE_NO_EXAMPLE
PRIORITY_QUEUE(pq2);  /* mainの外で宣言 */

int main(void){
    pq.clear();
    pq.push(3);
    pq.push(8);
    pq.push(5);
    printf("size: %zu\n", pq.size());
    printf("heap:");
    while (!pq.empty()){
        int value = pq.top();
        pq.pop();
        printf(" %d", value);
    }
    printf("\n");

    pq.push(8);
    pq2.push(100);
    pq2.push(30);
    printf("independent: pq=%d pq2=%d\n", pq.top(), pq2.top());
    pq2.pop();
    printf("pq2 after pop: %d\n", pq2.top());
    pq.clear();
    pq2.clear();

    int a[] = {8, 3, 5, 3};
    int n = (int)(sizeof(a) / sizeof(a[0]));
    sort(a, a + n);
    printf("sort:");
    for (int i = 0; i < n; i++) printf(" %d", a[i]);
    printf("\n");

    int *position = lower_bound(a, a + n, 5);
    printf("lower_bound 5: %td\n", position - a);
    printf("count 3: %td\n", upper_bound(a, a + n, 3)
                                    - lower_bound(a, a + n, 3));
    printf("binary_search 5: %d\n", binary_search(a, a + n, 5));
    printf("gcd: %d\n", gcd(12, 18));
    printf("lcm: %lld\n", lcm(12, 18));
    return 0;
}

#endif /* CPP_STYLE_NO_EXAMPLE */
