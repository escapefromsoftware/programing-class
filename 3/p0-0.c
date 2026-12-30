#include<stdio.h>

int main(){
    int* s;
    int p = 12;
    s = &p;
    printf("%d", s);
    return 0;
}