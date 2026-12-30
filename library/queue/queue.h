#ifndef CCPP_QUEUE_H
#define CCPP_QUEUE_H
#include "../common/common.h"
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
