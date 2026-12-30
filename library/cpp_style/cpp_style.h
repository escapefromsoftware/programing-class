#ifndef CCPP_CPP_STYLE_H
#define CCPP_CPP_STYLE_H
#include "../heap/heap.h"
#include "../sort/sort.h"
#include "../search/search.h"
#include "../math/math.h"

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
