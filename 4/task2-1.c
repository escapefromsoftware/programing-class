#include <stdio.h>
#include <stdlib.h>

int main() {
    int a, b;
    printf("Enter two integers: ");
    scanf("%d %d", &a, &b);
    int c[a][b];
    int cnt = 0;
    int* ptr = (int*)malloc(sizeof(int) * a * b);
    if (ptr == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }
    for (int i = 0; i < a; i++) {
        for (int j = 0; j < b; j++) {
            c[i][j] = cnt++;
        }
    }
    printf("Values in the 2D array:\n");
    for (int i = 0; i < a; i++) {
        for (int j = 0; j < b; j++) {
            printf("%d ", c[i][j]);
        }
        printf("\n");
    }
    free(ptr);
    return 0;
}