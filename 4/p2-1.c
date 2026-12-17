#include <stdio.h>
#include <stdlib.h>

int main() {
    int* ptr = (int*)malloc(sizeof(int));  // Allocate memory for an integer
    if (ptr == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }
    *ptr = 42;  // Assign a value to the allocated memory
    printf("Value: %d\n", *ptr);
    int a = *ptr;
    printf("Value of a: %d\n", a);
    printf("Value of ptr: %d\n", *ptr);
    printf("Address of ptr: %p\n", (void*)ptr);
    free(ptr);  // Free the allocated memory
    return 0;
}