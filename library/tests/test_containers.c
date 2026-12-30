#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <limits.h>

/* Guarded allocator: catches leaks, double frees and overwritten boundaries. */
typedef struct { unsigned char *raw; size_t size; } Allocation;
static Allocation allocations[8192];
static size_t live_allocations;
static void check_guard(const Allocation *a){
    for (size_t i = 0; i < 16; i++){
        assert(a->raw[i] == 0xa5);
        assert(a->raw[16 + a->size + i] == 0xa5);
    }
}
static void *checked_realloc(void *p, size_t n){
    size_t slot = 8192;
    if (p){
        for (size_t i = 0; i < 8192; i++)
            if (allocations[i].raw && allocations[i].raw + 16 == p){ slot = i; break; }
        assert(slot < 8192);
        check_guard(&allocations[slot]);
    } else {
        for (size_t i = 0; i < 8192; i++) if (!allocations[i].raw){ slot = i; break; }
        assert(slot < 8192);
        live_allocations++;
    }
    assert(n <= SIZE_MAX - 32);
    unsigned char *raw = realloc(allocations[slot].raw, n + 32);
    assert(raw);
    allocations[slot] = (Allocation){raw, n};
    memset(raw, 0xa5, 16);
    memset(raw + 16 + n, 0xa5, 16);
    return raw + 16;
}
static void checked_free(void *p){
    if (!p) return;
    for (size_t i = 0; i < 8192; i++){
        if (allocations[i].raw && allocations[i].raw + 16 == p){
            check_guard(&allocations[i]);
            free(allocations[i].raw);
            allocations[i] = (Allocation){0};
            live_allocations--;
            return;
        }
    }
    assert(!"invalid free");
}
#define realloc checked_realloc
#define free checked_free
#define HEAP_CAPACITY 128
#include "../c_cpp.h"
#include "../c_cpp.h" /* inclusion guards */

VECTOR(v);
VECTOR(v2);
VECTOR_OF(double, weights);
typedef struct { int hp; char name[8]; } Monster;
VECTOR_OF(Monster, monsters);
MATRIX(matrix);
MATRIX(matrix2);
STRING(s);
STRING(s2);
STACK(st);
STACK(st2);
QUEUE(q);
QUEUE(q2);
LIST(lst);
LIST(lst2);
SET(values);
SET(values2);
PRIORITY_QUEUE_MIN(minpq);
#undef realloc
#undef free

static void test_vector(void){
    int model[512]; size_t n = 0;
    v2.assign(2, 777);
    assert(v.begin() == v.end());
    assert(v.end() - v.begin() == 0);
    for (int step = 0; step < 12000; step++){
        int op = rand() % 10;
        if (n > 300) op = 2;
        int x = rand() % 1000 - 500;
        if (op == 0){ v.push_back(x); model[n++] = x; }
        else if (op == 1){
            size_t at = (size_t)rand() % (n + 1);
            v.insert(at, x);
            memmove(model + at + 1, model + at, (n - at) * sizeof(int));
            model[at] = x; n++;
        } else if (op == 2 && n){
            size_t at = (size_t)rand() % n;
            v.erase(at); memmove(model + at, model + at + 1, (n - at - 1) * sizeof(int)); n--;
        } else if (op == 3 && n){ v.pop_back(); n--; }
        else if (op == 4){
            size_t next = (size_t)rand() % 100;
            v.resize(next, x);
            for (size_t i = n; i < next; i++) model[i] = x;
            n = next;
        } else if (op == 5 && n){ size_t at = (size_t)rand() % n; v.set(at, x); model[at] = x; }
        else if (op == 6){ v.reserve(200); assert(v.capacity() >= 200); }
        else if (op == 7){
            n = (size_t)rand() % 80; v.assign(n, x);
            for (size_t i = 0; i < n; i++) model[i] = x;
        } else if (op == 8){ v.clear(); n = 0; }
        else if (op == 9){ v.destroy(); n = 0; assert(v.capacity() == 0); }
        assert(v.size() == n && v.empty() == (n == 0));
        assert(v.end() - v.begin() == (ptrdiff_t)n);
        for (size_t i = 0; i < n; i++) assert(v.at(i) == model[i] && v.data()[i] == model[i]);
        if (n) assert(v.front() == model[0] && v.back() == model[n - 1]);
        assert(v2.size() == 2 && v2.at(1) == 777);
    }
    v.destroy(); v2.destroy();
}

static void test_string(void){
    s2.assign("independent");
    assert(s.empty() && strcmp(s.c_str(), "") == 0);
    s.assign("abc"); s.append(s.c_str()); assert(strcmp(s.c_str(), "abcabc") == 0);
    s.insert(1, s.c_str() + 3); assert(strcmp(s.c_str(), "aabcbcabc") == 0);
    s.replace(0, 2, s.c_str() + 3); assert(strcmp(s.c_str(), "cbcabcbcbcabc") == 0);
    s.assign(s.c_str() + 2); assert(strcmp(s.c_str(), "cabcbcbcabc") == 0);
    s.assign("repaper"); assert(s.is_palindrome());
    s.assign("Hello!"); s.to_upper(); assert(s.compare("HELLO!") == 0);
    s.to_lower(); assert(s.compare("hello!") == 0);
    assert(s.equals_ignore_case("HELLO!") && !s.equals_ignore_case("hello"));
    assert(s.data() == s.c_str() && s.end() - s.begin() == 6);
    s.reverse(); assert(s.compare("!olleh") == 0);
    char model[2048] = ""; size_t n = 0;
    s.clear();
    for (int step = 0; step < 10000; step++){
        int op = rand() % 8;
        char text[12]; size_t length = (size_t)rand() % 10;
        for (size_t i = 0; i < length; i++) text[i] = (char)('a' + rand() % 5);
        text[length] = '\0';
        if (n > 1000) op = 1;
        if (op == 0){ s.append(text); memcpy(model + n, text, length + 1); n += length; }
        else if (op == 1){ s.assign(text); memcpy(model, text, length + 1); n = length; }
        else if (op == 2){
            size_t at = (size_t)rand() % (n + 1);
            s.insert(at, text);
            memmove(model + at + length, model + at, n - at + 1);
            memcpy(model + at, text, length); n += length;
        } else if (op == 3){
            size_t at = (size_t)rand() % (n + 1), remove_n = (size_t)rand() % 20;
            s.erase(at, remove_n);
            if (remove_n > n - at) remove_n = n - at;
            memmove(model + at, model + at + remove_n, n - at - remove_n + 1); n -= remove_n;
        } else if (op == 4){ s.push_back('x'); model[n++] = 'x'; model[n] = '\0'; }
        else if (op == 5 && n){ s.pop_back(); model[--n] = '\0'; }
        else if (op == 6 && n){ size_t at = (size_t)rand() % n; s.set(at, 'y'); model[at] = 'y'; }
        else if (op == 7){ s.clear(); n = 0; model[0] = '\0'; }
        assert(s.size() == n && s.length() == n && strcmp(s.c_str(), model) == 0);
        assert(s.empty() == (n == 0));
        if (n) assert(s.at(n - 1) == model[n - 1]);
        const char *found = strstr(model, "ab");
        assert(s.find("ab") == (found ? (size_t)(found - model) : CCPP_NPOS));
        assert(s.find_from("", n) == n && s.find_from("", n + 1) == CCPP_NPOS);
        size_t at = (size_t)rand() % (n + 1);
        char *part = s.substr(at, CCPP_NPOS);
        assert(strcmp(part, model + at) == 0);
        checked_free(part);
        assert(s2.compare("independent") == 0);
    }
    s.destroy(); s.destroy(); s2.destroy();
    assert(s.begin() == s.end() && s.end() - s.begin() == 0);
}

static void test_typed_vectors_matrix(void){
    assert(weights.begin() == weights.end());
    weights.push_back(0.5); weights.push_back(1.25);
    weights.insert(1, 2.5); weights.set(0, -0.5);
    assert(weights.size() == 3 && weights.at(1) == 2.5);
    weights.erase(1); weights.resize(4, 8.0);
    assert(weights.front() == -0.5 && weights.at(1) == 1.25 && weights.back() == 8.0);
    weights.pop_back(); weights.reserve(100); assert(weights.capacity() >= 100);
    weights.assign(3, 2.0); assert(weights.data()[2] == 2.0);
    weights.clear(); assert(weights.empty());
    weights.destroy(); assert(weights.capacity() == 0);
    Monster a = {100, "slime"}, b = {200, "orc"};
    monsters.push_back(a); monsters.insert(0, b);
    assert(monsters.at(0).hp == 200 && strcmp(monsters.at(1).name, "slime") == 0);
    monsters.data()[0].hp = 300; assert(monsters.front().hp == 300);
    monsters.resize(5, a); monsters.set(2, b); monsters.erase(1);
    assert(monsters.at(1).hp == 200 && monsters.back().hp == 100);
    monsters.destroy();
    int model[20][20] = {{0}}; size_t rows = 0, cols = 0;
    matrix2.resize(2, 2, 777);
    for (int step = 0; step < 3000; step++){
        if (rand() % 2 || !rows || !cols){
            size_t new_rows = (size_t)rand() % 20, new_cols = (size_t)rand() % 20;
            int value = rand() % 100;
            matrix.resize(new_rows, new_cols, value);
            for (size_t i = 0; i < new_rows; i++)
                for (size_t j = 0; j < new_cols; j++)
                    if (i >= rows || j >= cols) model[i][j] = value;
            rows = new_rows; cols = new_cols;
        } else {
            size_t i = (size_t)rand() % rows, j = (size_t)rand() % cols;
            int value = rand(); matrix.set(i, j, value); model[i][j] = value;
        }
        assert(matrix.rows() == rows && matrix.cols() == cols && matrix.size() == rows * cols);
        assert(matrix.empty() == (rows == 0 || cols == 0));
        for (size_t i = 0; i < rows; i++)
            for (size_t j = 0; j < cols; j++)
                assert(matrix.at(i, j) == model[i][j] && matrix.row(i)[j] == model[i][j]);
        assert(matrix2.at(1, 1) == 777);
    }
    matrix.clear(); assert(matrix.empty() && matrix.rows() == 0);
    matrix.destroy(); matrix2.destroy();
}

static void test_stack_queue(void){
    int model_stack[1024], model_queue[1024]; size_t ns = 0, nq = 0;
    st2.push(999); q2.push(888);
    for (int step = 0; step < 25000; step++){
        if (!ns || (ns < 800 && rand() % 2)){ int x = rand(); st.push(x); model_stack[ns++] = x; }
        else { assert(st.top() == model_stack[ns - 1]); st.pop(); ns--; }
        if (!nq || (nq < 800 && rand() % 2)){ int x = rand(); q.push(x); model_queue[nq++] = x; }
        else {
            assert(q.front() == model_queue[0]); q.pop(); nq--;
            memmove(model_queue, model_queue + 1, nq * sizeof(int));
        }
        if (step % 997 == 0){ st.clear(); q.clear(); ns = nq = 0; }
        assert(st.size() == ns && q.size() == nq);
        if (ns) assert(st.top() == model_stack[ns - 1]);
        if (nq) assert(q.front() == model_queue[0] && q.back() == model_queue[nq - 1]);
        assert(st2.top() == 999 && q2.front() == 888);
    }
    st.destroy(); st2.destroy(); q.destroy(); q2.destroy();
}

static CCppListNode *list_at(size_t at){
    CCppListNode *p = lst.begin();
    while (at--) p = p->next;
    return p;
}
static void test_list(void){
    int model[1024]; size_t n = 0;
    lst2.push_back(777);
    for (int step = 0; step < 15000; step++){
        int op = rand() % 9, x = rand() % 21 - 10;
        if (n > 800) op = 2;
        if (op == 0){ lst.push_front(x); memmove(model + 1, model, n * sizeof(int)); model[0] = x; n++; }
        else if (op == 1){ lst.push_back(x); model[n++] = x; }
        else if (op == 2 && n){ lst.pop_front(); n--; memmove(model, model + 1, n * sizeof(int)); }
        else if (op == 3 && n){ lst.pop_back(); n--; }
        else if (op == 4){
            size_t at = (size_t)rand() % (n + 1);
            CCppListNode *inserted = lst.insert(list_at(at), x);
            assert(inserted->value == x);
            memmove(model + at + 1, model + at, (n - at) * sizeof(int)); model[at] = x; n++;
        } else if (op == 5 && n){
            size_t at = (size_t)rand() % n;
            CCppListNode *p = list_at(at), *next = p->next;
            assert(lst.erase(p) == next);
            memmove(model + at, model + at + 1, (n - at - 1) * sizeof(int)); n--;
        } else if (op == 6){
            size_t write = 0, removed = 0;
            for (size_t i = 0; i < n; i++){
                if (model[i] == x) removed++;
                else model[write++] = model[i];
            }
            assert(lst.remove(x) == removed); n = write;
        } else if (op == 7){
            lst.reverse();
            for (size_t i = 0; i < n / 2; i++) swap_int(&model[i], &model[n - i - 1]);
        } else if (op == 8){ lst.clear(); n = 0; }
        assert(lst.size() == n && lst.empty() == (n == 0));
        CCppListNode *p = lst.begin(), *previous = NULL;
        for (size_t i = 0; i < n; i++){
            assert(p && p->value == model[i] && p->prev == previous);
            previous = p; p = p->next;
        }
        assert(p == lst.end());
        if (n) assert(lst.front() == model[0] && lst.back() == model[n - 1]);
        assert(lst2.front() == 777);
    }
    lst.destroy(); lst2.destroy();
}

static int walk_values[4096]; static size_t walk_count;
static void remember(int value){ assert(walk_count < 4096); walk_values[walk_count++] = value; }
static void test_set(void){
    bool present[201] = {0}; size_t n = 0;
    values2.insert(999);
    for (int step = 0; step < 10000; step++){
        int x = rand() % 201 - 100;
        if (rand() % 2){
            assert(values.insert(x) == !present[x + 100]);
            if (!present[x + 100]) n++;
            present[x + 100] = true;
        } else {
            assert(values.erase(x) == present[x + 100]);
            if (present[x + 100]) n--;
            present[x + 100] = false;
        }
        assert(values.size() == n && values.contains(x) == present[x + 100]);
        assert(values.count(x) == (size_t)present[x + 100]);
        const CCppSetNode *p = values.begin();
        for (int i = 0; i <= 200; i++) if (present[i]){
            assert(p && p->value == i - 100); p = set_next(p);
        }
        assert(p == values.end());
        for (int query = -101; query <= 101; query += 17){
            int lo = query, hi = query + 1;
            while (lo <= 100 && (lo < -100 || !present[lo + 100])) lo++;
            while (hi <= 100 && (hi < -100 || !present[hi + 100])) hi++;
            const CCppSetNode *lower = values.lower_bound(query), *upper = values.upper_bound(query);
            assert(lo > 100 ? !lower : lower && lower->value == lo);
            assert(hi > 100 ? !upper : upper && upper->value == hi);
        }
        assert(values2.contains(999) && values2.size() == 1);
    }
    values.clear();
    int input[] = {8, 3, 12, 1, 5, 10, 15};
    int pre[] = {8, 3, 1, 5, 12, 10, 15}, post[] = {1, 5, 3, 10, 15, 12, 8};
    for (size_t i = 0; i < 7; i++) values.insert(input[i]);
    walk_count = 0; values.preorder(remember); assert(walk_count == 7 && memcmp(pre, walk_values, sizeof(pre)) == 0);
    walk_count = 0; values.postorder(remember); assert(walk_count == 7 && memcmp(post, walk_values, sizeof(post)) == 0);
    const CCppSetNode *saved = values.find(10);
    values.erase(8); assert(values.find(10) == saved);
    values.clear();
    for (int i = 0; i < 2000; i++) values.insert(i);
    walk_count = 0; values.inorder(remember); assert(walk_count == 2000);
    for (int i = 0; i < 2000; i++) assert(walk_values[i] == i);
    values.destroy(); values2.destroy();
}

static void test_algorithms(void){
    int a[100], b[100];
    for (int trial = 0; trial < 200; trial++){
        size_t n = (size_t)rand() % 100;
        for (size_t i = 0; i < n; i++) a[i] = rand() % 101;
        assert(copy(a, a + n, b) == b + n);
        stable_sort(a, a + n); sort(b, b + n); assert(memcmp(a, b, n * sizeof(int)) == 0);
        assert(is_sorted(a, a + n));
        reverse(b, b + n); bubble_sort(b, b + n); assert(memcmp(a, b, n * sizeof(int)) == 0);
        reverse(b, b + n); selection_sort(b, b + n); assert(memcmp(a, b, n * sizeof(int)) == 0);
        reverse(b, b + n); insertion_sort(b, b + n); assert(memcmp(a, b, n * sizeof(int)) == 0);
        reverse(b, b + n); bucket_sort(b, b + n, 100); assert(memcmp(a, b, n * sizeof(int)) == 0);
        long long sum = 0; size_t matches = 0;
        for (size_t i = 0; i < n; i++){ sum += a[i]; if (a[i] == 5) matches++; }
        assert(accumulate(a, a + n, 7) == sum + 7 && count(a, a + n, 5) == matches);
        if (n){ assert(*min_element(a, a + n) == a[0]); assert(*max_element(a, a + n) == a[n - 1]); }
        int *end = unique(a, a + n);
        for (int *p = a; p != end; p++) if (p != a) assert(p[-1] < *p);
    }
    fill(a, a + 10, 7); assert(count(a, a + 10, 7) == 10);
    replace(a, a + 10, 7, 9); assert(count(a, a + 10, 9) == 10);
    assert(remove_value(a, a + 10, 9) == a);
    iota(a, a + 10, -5); assert(a[0] == -5 && a[9] == 4);
    assert(min(INT_MIN, INT_MAX) == INT_MIN && max(INT_MIN, INT_MAX) == INT_MAX);
    assert(min_element(a, a) == a && unique(a, a) == a);
    assert(is_sorted(a, a));
    minpq.push(INT_MAX); minpq.push(INT_MIN); minpq.push(0);
    assert(minpq.top() == INT_MIN); minpq.pop();
    assert(minpq.top() == 0); minpq.pop();
    assert(minpq.top() == INT_MAX); minpq.pop();
    assert(minpq.empty());
    int model[128]; size_t n = 0;
    for (int step = 0; step < 5000; step++){
        if (!n || (n < 128 && rand() % 2)){
            int value = rand() % 1000 - 500;
            minpq.push(value); model[n++] = value;
        } else {
            size_t best = 0;
            for (size_t i = 1; i < n; i++) if (model[i] < model[best]) best = i;
            assert(minpq.top() == model[best]); minpq.pop(); model[best] = model[--n];
        }
        assert(minpq.size() == n);
    }
    minpq.clear();
}

int main(void){
    srand(20261217);
    test_vector(); test_string(); test_typed_vectors_matrix();
    test_stack_queue(); test_list(); test_set(); test_algorithms();
    assert(live_allocations == 0);
    puts("PASS: vector/string/stack/queue/list/set, independent containers, algorithms, min-heap, guarded allocations and no leaks");
    return 0;
}
