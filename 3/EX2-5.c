#include<stdio.h>

void cal(int x, int y, int* add, int* sub);

int main(){
    int n1,n2;

    scanf("%d %d", &n1, &n2);

    cal(n1, n2, &n1, &n2);

    printf("add = %d, sub = %d\n", n1, n2);

    return 0;
}

void cal(int x, int y, int* add, int* sub){
    *add = x + y;
    *sub = x - y;
}