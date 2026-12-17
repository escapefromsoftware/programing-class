#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int setPalindrome(char* s) {
    int len = strlen(s);
    for (int i = 0; i < len / 2; i++) {
        if (s[i] != s[len - 1 - i]) {
            return 0;
        }
    }
    return 1;
}

int main() {
    char* s = (char*)malloc(sizeof(char) * 100);
    if (s == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }
    printf("Enter a string: ");
    scanf("%s", s);
    if (setPalindrome(s)) {
        printf("True\n");
    } else {
        printf("False\n");
    }
    free(s);
    return 0;
}