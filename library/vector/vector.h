#ifndef CCPP_VECTOR_H
#define CCPP_VECTOR_H
#include "../common/common.h"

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
