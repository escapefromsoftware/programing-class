#include "heap.h"

int main(void){
    heap_init();
    heap_push(3);
    heap_push(8);
    heap_push(5);
    int value;
    while (heap_pop(&value)) printf("%d ", value);
    printf("\n");
    return 0;
}
