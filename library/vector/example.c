#include "vector.h"

VECTOR(v);
VECTOR(v2);
int main(void){
    v.push_back(8); v.push_back(3); v.push_back(5);
    v2.assign(2, 100);
    v.insert(1, 9); v.erase(0);
    for (int *it = v.begin(); it != v.end(); it++) printf("%d ", *it);
    printf("| other=%d\n", v2.front());
    v.destroy(); v2.destroy();
    return 0;
}
