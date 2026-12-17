#include<stdio.h>

#define SIZE 10
double stack[SIZE];
int sp;

void push(double value);
double pop(void);
int isFull(void);
int isEmpty(void);
void answer(void);
void reset(void);

int main(void){
    reset();
    double cal1, cal2;

    while(1){
        int resp;
        double data;

        printf("1:add, 2:subtract, 3:multiply, 4:divide, 5:input, 6:reset, 9:display answer, 0:exit\n");
        scanf("%d", &resp);

        if(resp == 9) break;
        switch(resp){
            case 1:
                    if(sp < 2) {
                    printf("スタックにデータが2つ以上ありません。5を押してデータを入力してください。\n"); 
                    break; 
                    } 
                    cal1 = pop();
                    cal2 = pop();
                    push(cal1 + cal2);
                    break;

            case 2:
                    if(sp < 2){ 
                    printf("スタックにデータが2つ以上ありません。5を押してデータを入力してください。\n");
                    break;
                    } 
                    cal1 = pop();
                    cal2 = pop();
                    push(cal2 - cal1);
                    break;

            case 3:
                    if(sp < 2) { 
                        printf("スタックにデータが2つ以上ありません。5を押してデータを入力してください。\n");
                        break; 
                    } 
                    cal1 = pop();
                    cal2 = pop();
                    push(cal1 * cal2);
                    break;

            case 4:
                    if(sp < 2) { 
                        printf("スタックにデータが2つ以上ありません。5を押してデータを入力してください。\n");
                        break; 
                    }
                    if(stack[sp - 1] == 0) { 
                        printf("error: 0で割ることはできません。\n"); 
                        return 0; 
                    }
                    cal1 = pop();
                    cal2 = pop();
                    push(cal2 / cal1);
                    break;

            case 5:
                    printf("input data : ");
                    scanf("%lf", &data);
                    push((double)data);
                    break;

            case 6:
                    reset();
                    printf("スタックを初期化しました。\n");
                    break;

            case 0:return 0;
        }
    }
    answer();

    return 0;
}

void push(double value){
    if(isFull()){
        printf("スタックが満杯で入りませんでした。\n");
        return;
    }else{
    stack[sp++] = value;
    }
}

void answer(void){
    if(isEmpty()){
        printf("スタックが空で計算できませんでした。\n");
        return;
    }
    else{
    printf("answer : %f\n", stack[sp - 1]);
    }
}


void reset(void){
    for(int i = 0; i < SIZE; i++){
        stack[i] = 0.0;
    }
    sp = 0;
}

double pop(void){
    if(isEmpty()){
        printf("スタックが空で取り出せませんでした。\n");
        return -1;
    }
    return stack[--sp];
}

int isFull(void){
    if(sp == SIZE){
        return 1; // スタックが満杯
    }
    return 0; // スタックが満杯ではない
}

int isEmpty(void){
    if(sp == 0){
        return 1; // スタックが空
    }
    return 0; // スタックが空ではない
}