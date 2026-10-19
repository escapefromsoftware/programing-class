#include <stdio.h>

void cat_data(int *data1, const int *data2, int len2, int given);

int main(){
    int data1[7] = {1, 2};
    const int data2[5] = {3, 4, 5, 6, 7};
    int len2 = sizeof(data2) / sizeof(data2[0]);
    int given = sizeof(data1) / sizeof(data1[0]);
    if(len2 > given){
        return 1;
    }
    cat_data(data1, data2, len2, given);
    for(int i = 0; i < given; i++){
        printf("data1[%d] = %d\n", i, data1[i]);
    }
    return 0;
}

void cat_data(int *data1, const int *data2, int len2, int given){
    int pos = 0;

    while(pos < given && data1[pos] != 0){
        pos++;
    }

    for(int i = 0; i < len2 && pos < given; i++, pos++){
        data1[pos] = data2[i];
    }
}





































































/*
          ┌─────────┐
          │ 炊飯中  │
          └────┬────┘
               │
        　 ∧＿∧
          (・∀・)
       ┌──┴──┴──┐
       │  USB米  │
       └○─────○─┘
          ≡≡≡≡

    ※ この配列は時速40kmで炊けます
*/