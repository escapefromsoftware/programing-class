#ifndef CCPP_HEAP_H
#define CCPP_HEAP_H
#include "../common/common.h"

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
