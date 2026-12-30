#include "c_library.h"

int main(void){
    heap_init();
    heap_push(3);
    heap_push(8);
    heap_push(5);

    int value;
    printf("heap:");
    while (heap_pop(&value)){
        printf(" %d", value);
    }
    printf("\n");

    int a[] = {8, 3, 5, 3};
    int n = (int)(sizeof(a) / sizeof(a[0]));
    sort_int_asc(a, n);
    printf("sort:");
    for (int i = 0; i < n; i++) printf(" %d", a[i]);
    printf("\n");

    printf("search 5: %d\n", binary_search_int(a, n, 5));
    printf("count 3: %d\n", upper_bound_int(a, n, 3)
                                  - lower_bound_int(a, n, 3));
    printf("gcd: %d\n", gcd_int(12, 18));
    printf("lcm: %lld\n", lcm_int(12, 18));
    return 0;
}
