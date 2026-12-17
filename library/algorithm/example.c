#include "algorithm.h"

int main(void){
    int a[] = {8, 3, 5, 3};
    sort(a, a + 4);
    printf("count 3: %zu, sum: %lld\n", count(a, a + 4, 3), accumulate(a, a + 4, 0));
    reverse(a, a + 4);
    for (int i = 0; i < 4; i++) printf("%d ", a[i]);
    printf("\n"); return 0;
}
