#ifndef CCPP_SET_H
#define CCPP_SET_H
#include "../common/common.h"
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
