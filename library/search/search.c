#include "search.h"

int main(void){
    int a[] = {3, 3, 5, 8};
    int n = (int)(sizeof(a) / sizeof(a[0]));
    printf("linear 5: %d\n", linear_search_int(a, n, 5));
    printf("binary 5: %d\n", binary_search_int(a, n, 5));
    printf("lower 3: %d\n", lower_bound_int(a, n, 3));
    printf("upper 3: %d\n", upper_bound_int(a, n, 3));
    printf("count 3: %d\n", upper_bound_int(a, n, 3)
                                  - lower_bound_int(a, n, 3));
    return 0;
}
