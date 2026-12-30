#ifndef CCPP_STACK_H
#define CCPP_STACK_H
#include "../vector/vector.h"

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
