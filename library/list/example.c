#include "list.h"

LIST(lst);
int main(void){
    lst.push_back(3); lst.push_back(8); lst.push_front(1);
    lst.insert(lst.find(8), 5);
    for (CCppListNode *it = lst.begin(); it != lst.end(); it = it->next)
        printf("%d ", it->value);
    printf("\n"); lst.destroy(); return 0;
}
