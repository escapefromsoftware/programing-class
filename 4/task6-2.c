#include <stdio.h>
#include <stdlib.h>

#define MAX 100

int heap[MAX + 1];
int sz = 0;

//必要があれば，関数をいくつでも追加して良い


void swap(int* x, int* y){
    int tmp = *x;
    *x = *y;
    *y = tmp;
}

int top(void){
    return heap[1];
}

// 追加する：末尾に置いて、上へ動かす
void push(int x){

    heap[++sz] = x;
    int i = sz;

    while (i > 1){
        int parent = i / 2;

        if (heap[parent] >= heap[i]) break;

        swap(&heap[parent], &heap[i]);
        i = parent;
    }
}

// 最大値を取り出す：末尾を根に移して、下へ動かす
int pop(void){
    int result = top();

    heap[1] = heap[sz];
    sz--;

    int i = 1;

    // 左の子がある間、繰り返す
    while (2 * i <= sz){
        int left = 2 * i;
        int right = 2 * i + 1;

        // 大きい方の子を選ぶ
        int child = left;
        if (right <= sz && heap[right] > heap[left]){
            child = right;
        }

        if (heap[i] >= heap[child]) break;

        swap(&heap[i], &heap[child]);
        i = child;
    }

    return result;
}

int atk(){
    int x = pop();
    push(x / 2);
    return x / 2;
}

int solve(){
    int ret = 0, q, n, total = 0;
    scanf("%d %d", &n, &q); //ここに入力を受ける処理を書く

    int* d = (int*)malloc(sizeof(int) * n);
    for (int i = 0; i < n; i++){
        scanf("%d", &d[i]); //ここに入力を受ける処理を書く
        push(d[i]);
        total += d[i]; //ここにヒープに追加する処理を書く
    }
    for (int i = 0; i < q; i++) {
        atk(); //ここに攻撃処理を書く
    }

    for (int i = 1; i <= sz; i++){
        ret += heap[i];
    }


    // ここにプログラムを書く
    //ret に答えを入れてメイン関数に返す
    //入力を受ける部分も自分で書いてください
    //今日の分を含め過去の授業のプログラムが
    //参考になるはずです
    return ret;
}

//メイン関数はいじらなくて良い
int main(void){
    printf("%d\n", solve());
    return 0;
}
