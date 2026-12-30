#include "../c_cpp.h"

VECTOR(v);
STRING(s);
STACK(st);
QUEUE(q);
LIST(lst);
SET(values);
PRIORITY_QUEUE(other);
PRIORITY_QUEUE_MIN(smallest);

int main(void){
    v.push_back(8); v.push_back(3); v.push_back(5);
    sort(v.begin(), v.end());
    printf("vector:");
    for (int *it = v.begin(); it != v.end(); it++) printf(" %d", *it);
    printf("\n");
    s.assign("Hello"); s.append(" C(Cpp)"); printf("string: %s\n", s.c_str());
    st.push(1); st.push(2); q.push(1); q.push(2);
    printf("stack=%d queue=%d\n", st.top(), q.front());
    lst.push_back(3); lst.push_front(1);
    values.insert(8); values.insert(3); values.insert(8);
    printf("list=%zu set=%zu\n", lst.size(), values.size());
    pq.push(8); other.push(100); smallest.push(8); smallest.push(3);
    printf("pq=%d other=%d min=%d\n", pq.top(), other.top(), smallest.top());
    v.destroy(); s.destroy(); st.destroy(); q.destroy(); lst.destroy(); values.destroy();
    pq.clear(); other.clear(); smallest.clear();
    return 0;
}
