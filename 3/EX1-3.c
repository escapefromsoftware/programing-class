#include<stdio.h>

#define SIZE 5
int stack[SIZE];
int sp;

void push(int value);
int pop(void);
int isFull(void);
int isEmpty(void);
int display(void);
int initialize(void);

int main(void){
    sp = 0;
    int resp, data;

    while(1){
        printf("1:push, 2:pop, 3: initialize, 0:end\n");
        scanf("%d", &resp);

        if(!resp) break;
        switch(resp){
            case 1:printf("push : ");scanf("%d", &data);push(data);break;
            case 2:printf("pop : %d\n", pop());break;
            case 3:initialize();printf("スタックを初期化しました。\n");break;
        }
        printf("sp=%d\n", sp);
    }
    printf("\n");
    display();
    return 0;
    }

void push(int value){
    if(isFull()){
        printf("スタックが満杯で入りませんでした。\n");
        return;
    }
    stack[sp++] = value;
}

int pop(void){
    if(isEmpty()){
        printf("スタックが空で取り出せませんでした。\n");
        return -1;
    }
    return stack[--sp];
}

int isFull(void){
    if(sp >= SIZE){
        return 1; // スタックが満杯
    }
    return 0; // スタックが満杯ではない
}

int isEmpty(void){
    if(sp <= 0){
        return 1; // スタックが空
    }
    return 0; // スタックが空ではない
}

int display(void){
    if(isEmpty()){
        printf("スタックが空です。\n");
        return -1;
    }
    else{
        printf("スタックの内容:\n");
        for(int i = sp - 1; i >= 0; i--){
            printf("stack[%d] = %d\n", i, stack[i]);
        }
        return 0;
    }
}

int initialize(void){
    for(int i = 0; i < SIZE; i++){
        stack[i] = 0; // スタックの要素を初期化
    }
    sp = 0;
    return 0;
}