#ifndef CCPP_STRING_H
#define CCPP_STRING_H
#include "../common/common.h"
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
