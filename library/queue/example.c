#include "queue.h"

QUEUE(q);
int main(void){
    q.push(3); q.push(8); q.push(5);
    while (!q.empty()){ printf("%d ", q.front()); q.pop(); }
    printf("\n"); q.destroy(); return 0;
}
