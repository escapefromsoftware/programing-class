#include<stdio.h>

#define SIZE 5
int queue[SIZE];
int head, tail;
int t = 0;

void enqueue(int value);
int dequeue(void);
int isFull(void);
int isEmpty(void);
int display(void);
int initialize(void);

int main(void){
    head = tail = 0;
    int resp, data, i;

    while(1){
        printf("1:enqueue, 2:dequeue, 3:initialize, 0:end\n");
        scanf("%d", &resp);

        if(!resp) break;
        switch(resp){
            case 1:printf("enqueue : ");scanf("%d", &data);enqueue(data);break;
            case 2:printf("dequeue : %d\n", dequeue());break;
            case 3:initialize();printf("キューを初期化しました。\n");break;
        }
        printf("head=%d, tail=%d\n", head, tail);
    }
    printf("\n");
    display();
    return 0;
}

void enqueue(int value){
    if(isFull()){
        printf("キューが満杯で入りませんでした。\n");
        return;
    }
    else{
    queue[tail++] = value;
}
    tail = tail % SIZE;
    t++;
}

int dequeue(void){
    if(isEmpty()){
        printf("キューが空で取り出せませんでした。\n");
        return -1;
    }
    int value = queue[head];
    head = (head + 1) % SIZE;
    t--;
    return value;
}

int isFull(void){
    if(t){
    if(tail % SIZE == head){
        return 1; // キューが満杯
    }
}
    return 0; // キューが満杯ではない
}

int isEmpty(void){
    if(head == tail && t == 0){
        return 1; // キューが空
    }
    return 0; // キューが空ではない
}

int display(void){
    if(isEmpty()){
        printf("キューが空です。\n");
        return -1;
    }
    else{
        printf("キューの内容:\n");
        int i = head;
    for(int j = 0; j < t; j++){
        printf("queue[%d] = %d\n", i, queue[i]);
        i++;
        i = i % SIZE;
    }
    }
    return 0;
}

int initialize(void){
    for(int i = 0; i < SIZE; i++){
        queue[i] = 0; // キューの要素を初期化
    }
    head = tail = t = 0;
    return 0;
}
