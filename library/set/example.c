#include "set.h"

SET(values);
static void show(int x){ printf("%d ", x); }
int main(void){
    values.insert(8); values.insert(3); values.insert(12); values.insert(5);
    values.insert(3);
    printf("inorder: "); values.inorder(show); printf("\n");
    printf("contains 5: %d, size: %zu\n", values.contains(5), values.size());
    values.erase(8); values.destroy(); return 0;
}
