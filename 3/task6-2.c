#include <stdio.h>
#include <math.h>

typedef struct {
    int id;
    double height;
    double weight;
} Body;

int main(void){
    Body data[5] = {
        {1, 165, 60},
        {2, 170, 68},
        {3, 160, 50},
        {4, 180, 75},
        {5, 175, 80}
    };
    double ave = 0.0;
    double std = 0.0;

    for(int i=0; i<4; i++){
        for(int j=0; j<4-i; j++){
            if(data[j].height > data[j+1].height){
                Body temp = data[j];
                data[j] = data[j+1];
                data[j+1] = temp;
            }
        }
    }

    printf("id height[cm] weight[kg]\n");
    for(int i=0; i<5; i++){
        printf("%d %.0f %.0f\n", data[i].id, data[i].height, data[i].weight);
    }

    for(int i=2; i<5; i++){
        ave += data[i].height;
    }
    ave /= 3.0;

    for(int i=2; i<5; i++){
        double diff = data[i].height - ave;
        std += diff * diff;
    }
    std = sqrt(std / 3.0);

    printf("ave = %.1f\n", ave);
    printf("std = %.1f\n", std);

    return 0;
}
