#include "cpp_style.h"

/* ---------- 使用例：最後のmainを問題に合わせて書き換える ---------- */

#ifndef CPP_STYLE_NO_EXAMPLE
PRIORITY_QUEUE(pq2);  /* mainの外で宣言 */

int main(void){
    pq.clear();
    pq.push(3);
    pq.push(8);
    pq.push(5);
    printf("size: %zu\n", pq.size());
    printf("heap:");
    while (!pq.empty()){
        int value = pq.top();
        pq.pop();
        printf(" %d", value);
    }
    printf("\n");

    pq.push(8);
    pq2.push(100);
    pq2.push(30);
    printf("independent: pq=%d pq2=%d\n", pq.top(), pq2.top());
    pq2.pop();
    printf("pq2 after pop: %d\n", pq2.top());
    pq.clear();
    pq2.clear();

    int a[] = {8, 3, 5, 3};
    int n = (int)(sizeof(a) / sizeof(a[0]));
    sort(a, a + n);
    printf("sort:");
    for (int i = 0; i < n; i++) printf(" %d", a[i]);
    printf("\n");

    int *position = lower_bound(a, a + n, 5);
    printf("lower_bound 5: %td\n", position - a);
    printf("count 3: %td\n", upper_bound(a, a + n, 3)
                                    - lower_bound(a, a + n, 3));
    printf("binary_search 5: %d\n", binary_search(a, a + n, 5));
    printf("gcd: %d\n", gcd(12, 18));
    printf("lcm: %lld\n", lcm(12, 18));
    return 0;
}

#endif /* CPP_STYLE_NO_EXAMPLE */
