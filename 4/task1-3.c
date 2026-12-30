#include <stdio.h>

int isPalindrome(char s[]) {
    int i;
    for (i = 0; s[i] != '\0'; i++);
    for (int j = 0; j < i / 2; j++) {
        if (s[j] != s[i - j - 1]) {
            return 0;
        }
    }
    return 1;
    // 回文になっているとき１を返す
    // 回文になっていないとき０を返す
}

// メイン関数は書き換えなくてよいです
int main() {
    char s[100];
    scanf("%s", s);
    printf("%s -> %d\n", s, isPalindrome(s));
    return 0;
}