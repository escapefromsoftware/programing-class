#include "matrix.h"

MATRIX(m);
int main(void){
    m.resize(2, 3, 0);
    for (size_t i = 0; i < m.rows(); i++){
        for (size_t j = 0; j < m.cols(); j++){
            m.set(i, j, (int)(i * m.cols() + j + 1));
            printf("%d ", m.row(i)[j]);
        }
        printf("\n");
    }
    m.destroy(); return 0;
}
