#define HEAP_CAPACITY 128
#define main library_demo_main
#include "../all_in_one/c_library.c"
#undef main
#include <assert.h>
#include <limits.h>

int main(void){
    int out = 777;
    heap_init();
    assert(heap_empty() && heap_size() == 0);
    assert(!heap_top(&out) && out == 777);
    assert(!heap_pop(&out) && out == 777);

    int ref[HEAP_CAPACITY], count = 0;
    srand(42);
    for (int step = 0; step < 10000; step++){
        if (count == 0 || (count < HEAP_CAPACITY && rand() % 2)){
            int value = rand() % 201 - 100;
            if (step % 101 == 0) value = INT_MIN;
            if (step % 103 == 0) value = INT_MAX;
            ref[count++] = value;
            assert(heap_push(value));
        } else {
            int best = 0;
            for (int j = 1; j < count; j++){
                if (ref[j] > ref[best]) best = j;
            }
            assert(heap_top(&out) && out == ref[best]);
            assert(heap_pop(&out) && out == ref[best]);
            ref[best] = ref[--count];
        }
        assert(heap_size() == count);
        assert(heap_empty() == (count == 0));
    }
    heap_init();
    for (int i = 0; i < HEAP_CAPACITY; i++) assert(heap_push(i));
    assert(!heap_push(999));
    for (int i = HEAP_CAPACITY - 1; i >= 0; i--){
        assert(heap_pop(&out) && out == i);
    }
    assert(!heap_pop(&out));
    assert(heap_push(INT_MIN));
    assert(heap_pop(&out) && out == INT_MIN);

    int edges[] = {INT_MAX, 0, INT_MIN, -1, INT_MAX};
    int expected[] = {INT_MIN, -1, 0, INT_MAX, INT_MAX};
    sort_int_asc(edges, 5);
    for (int i = 0; i < 5; i++) assert(edges[i] == expected[i]);
    sort_int_desc(edges, 5);
    for (int i = 0; i < 5; i++) assert(edges[i] == expected[4 - i]);

    for (int trial = 0; trial < 300; trial++){
        int a[100], frequency[41] = {0};
        int n = rand() % 101;
        for (int i = 0; i < n; i++){
            a[i] = rand() % 41 - 20;
            frequency[a[i] + 20]++;
        }
        sort_int_asc(a, n);
        int pos = 0;
        for (int v = -20; v <= 20; v++){
            for (int j = 0; j < frequency[v + 20]; j++){
                assert(a[pos++] == v);
            }
        }
        for (int x = -21; x <= 21; x++){
            int lower = 0, upper = 0;
            while (lower < n && a[lower] < x) lower++;
            while (upper < n && a[upper] <= x) upper++;
            int expected_index = lower < upper ? lower : -1;
            assert(lower_bound_int(a, n, x) == lower);
            assert(upper_bound_int(a, n, x) == upper);
            assert(binary_search_int(a, n, x) == expected_index);
            assert(linear_search_int(a, n, x) == expected_index);
        }
        sort_int_desc(a, n);
        pos = 0;
        for (int v = 20; v >= -20; v--){
            for (int j = 0; j < frequency[v + 20]; j++){
                assert(a[pos++] == v);
            }
        }
    }
    for (int a = 0; a <= 100; a++){
        for (int b = 0; b <= 100; b++){
            int expected_gcd = 0;
            for (int d = 1; d <= 100; d++){
                if (a % d == 0 && b % d == 0) expected_gcd = d;
            }
            if (a == 0 && b == 0) expected_gcd = 0;
            assert(gcd_int(a, b) == expected_gcd);
            if (a == 0 || b == 0) assert(lcm_int(a, b) == 0);
            else assert(lcm_int(a, b) == (long long)a * b / expected_gcd);
        }
    }
    assert(lcm_int(INT_MAX, INT_MAX - 1)
           == (long long)INT_MAX * (INT_MAX - 1));
    puts("PASS: heap 10000 operations/capacity/empty/extremes; sort/search 300 cases; gcd/lcm 10201 pairs");
    return 0;
}
