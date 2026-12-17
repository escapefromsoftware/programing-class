#include<stdio.h>

char a;
char b;
int c;
char d;
double e;

int main(){
    printf("char型の変数aのアドレスは%pです。\n", &a);
    printf("char型の変数bのアドレスは%pです。\n", &b);
    printf("int型の変数cのアドレスは%pです。\n", &c);
    printf("char型の変数dのアドレスは%pです。\n", &d);
    printf("double型の変数eのアドレスは%pです。\n", &e);
    return 0;
}