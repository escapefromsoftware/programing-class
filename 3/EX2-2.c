#include<stdio.h>

int main(){
    int a = 1;
    int* p ;
    p = &a;
    *p = 10;
    printf("%d\n", a);
    return 0;
}