#ifndef CCPP_LIST_H
#define CCPP_LIST_H
#include "../common/common.h"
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
