#include <stdio.h>

int main(void)
{
    int x = 3;
    int *p = &x;
    int y = *p;
    *p = 7;

    printf("%d, %d, %d", x, y, *p);
    return 0;
}