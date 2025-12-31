#include <stdio.h>

int main(void)
{
    int a;
    char ch;
    if (scanf("%d", &a) != 1)
        return 0;
    if (scanf(" %c", &ch) != 1)
        return 0;

    int b = (a + 1) / 2;
    for (int i = 0; i < b; i++) {
        for (int j = 0; j < a; j++)
            putchar(ch);
        putchar('\n');
    }
    return 0;
}
