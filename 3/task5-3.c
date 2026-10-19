#include<stdio.h>

struct s{
    int a[3];
};

int main(){
    struct s x = {{10, 20, 30}};
    struct s y = {{40, 50, 60}};

    //x.a = y.a; // This line will cause a compilation error because arrays cannot be assigned directly in C.
    printf("x.a[1] = %d\n", x.a[1]);

    x = y; // This line is valid because the entire struct can be assigned.
    printf("x.a[1] = %d\n", x.a[1]);

    return 0;
}