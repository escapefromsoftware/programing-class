#include "sort.h"

int main(void){
    int a[] = {8, 3, 5, 3};
    int n = (int)(sizeof(a) / sizeof(a[0]));
    sort_int_asc(a, n);
    for (int i = 0; i < n; i++) printf("%d ", a[i]);
    printf("\n");
    sort_int_desc(a, n);
    for (int i = 0; i < n; i++) printf("%d ", a[i]);
    printf("\n");
    return 0;
}
