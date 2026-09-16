#include<stdio.h>

double mul(double x, double y);

int main(){
    double a,b;
    double (*pm)(double,double);

    printf("2つの数値を入力してください。\n");
    scanf("%lf %lf", &a, &b);
    pm = mul;
    printf("mul = %f\n", (*pm)(a, b));

    return 0;
}

double mul(double x, double y){
    return x * y;
}