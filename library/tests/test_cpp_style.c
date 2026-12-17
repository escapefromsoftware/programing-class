#define CPP_STYLE_NO_EXAMPLE
#define HEAP_CAPACITY 128
#define main cpp_style_demo_main
#include "../cpp_style/cpp_style.c"
#undef main
#include <assert.h>
#include <limits.h>

PRIORITY_QUEUE(pq2);
PRIORITY_QUEUE(other);

int main(void){
    pq.clear();
    assert(pq.empty() && pq.size() == 0);
    int reference[HEAP_CAPACITY], n = 0;
    srand(123);
    for (int step = 0; step < 10000; step++){
        if (n == 0 || (n < HEAP_CAPACITY && rand() % 2)){
            int x = rand() % 201 - 100;
            if (step % 101 == 0) x = INT_MIN;
            if (step % 103 == 0) x = INT_MAX;
            reference[n++] = x;
            pq.push(x);
        } else {
            int best = 0;
            for (int i = 1; i < n; i++){
                if (reference[i] > reference[best]) best = i;
            }
            assert(pq.top() == reference[best]);
            pq.pop();
            reference[best] = reference[--n];
        }
        assert(pq.size() == (size_t)n);
        assert(pq.empty() == (n == 0));
    }
    pq.clear();
    assert(pq.empty());
    for (int i = 0; i < HEAP_CAPACITY; i++) pq.push(i);
    for (int i = HEAP_CAPACITY - 1; i >= 0; i--){
        assert(pq.top() == i);
        pq.pop();
    }
    /* ドットなしの既存APIとも同じヒープを共有する。 */
    clear();
    pq.push(9);
    assert(top() == 9);
    pop();
    assert(pq.empty());
    push(7);
    assert(pq.top() == 7);
    pq.clear();
    assert(empty());

    const PriorityQueue *queues[] = {&pq, &pq2, &other};
    int models[3][HEAP_CAPACITY], counts[3] = {0};
    for (int k = 0; k < 3; k++) queues[k]->clear();
    for (int step = 0; step < 15000; step++){
        int k = rand() % 3;
        const PriorityQueue *current = queues[k];
        if (step % 257 == 0){
            current->clear();
            counts[k] = 0;
        } else if (counts[k] == 0 || (counts[k] < HEAP_CAPACITY && rand() % 2)){
            int value = rand() % 1001 - 500;
            current->push(value);
            models[k][counts[k]++] = value;
        } else {
            int best = 0;
            for (int i = 1; i < counts[k]; i++){
                if (models[k][i] > models[k][best]) best = i;
            }
            assert(current->top() == models[k][best]);
            current->pop();
            models[k][best] = models[k][--counts[k]];
        }
        for (int j = 0; j < 3; j++){
            assert(queues[j]->size() == (size_t)counts[j]);
            assert(queues[j]->empty() == (counts[j] == 0));
            if (counts[j] > 0){
                int best = models[j][0];
                for (int i = 1; i < counts[j]; i++){
                    if (models[j][i] > best) best = models[j][i];
                }
                assert(queues[j]->top() == best);
            }
        }
    }
    for (int k = 0; k < 3; k++){
        queues[k]->clear();
        for (int i = 0; i < HEAP_CAPACITY; i++) queues[k]->push(i + k);
    }
    for (int k = 0; k < 3; k++){
        for (int i = HEAP_CAPACITY - 1; i >= 0; i--){
            assert(queues[k]->top() == i + k);
            queues[k]->pop();
        }
        assert(queues[k]->empty());
    }

    int a[100];
    for (int trial = 0; trial < 300; trial++){
        int length = rand() % 101;
        for (int i = 0; i < length; i++) a[i] = rand() % 41 - 20;
        sort(a, a + length);
        for (int i = 1; i < length; i++) assert(a[i - 1] <= a[i]);
        for (int x = -21; x <= 21; x++){
            int lower = 0, upper = 0;
            while (lower < length && a[lower] < x) lower++;
            while (upper < length && a[upper] <= x) upper++;
            assert(lower_bound(a, a + length, x) == a + lower);
            assert(upper_bound(a, a + length, x) == a + upper);
            assert(binary_search(a, a + length, x) == (lower < upper));
            int *wanted = lower < upper ? a + lower : a + length;
            assert(find(a, a + length, x) == wanted);
        }
        sort_desc(a, a + length);
        for (int i = 1; i < length; i++) assert(a[i - 1] >= a[i]);
    }
    int extremes[] = {INT_MAX, INT_MIN, 0};
    sort(extremes, extremes + 3);
    assert(extremes[0] == INT_MIN && extremes[2] == INT_MAX);
    assert(gcd(12, 18) == 6 && gcd(0, 0) == 0);
    assert(lcm(12, 18) == 36 && lcm(0, 12) == 0);
    puts("PASS: C(Cpp) pq.* heap 10000 operations + 3 independent queues/15000 operations; sort/pointer searches 300 cases; extremes and math");
    return 0;
}
