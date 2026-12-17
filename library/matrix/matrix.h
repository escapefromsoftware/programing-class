#ifndef CCPP_MATRIX_H
#define CCPP_MATRIX_H
#include "../common/common.h"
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
