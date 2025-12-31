#include <stdio.h>
#include <math.h>

int main(void)
{
    int num;
    char ch;
    if (scanf("%d %c", &num, &ch) != 2)
        return 0;

    int h = (int)sqrt((double)((num + 1) / 2));
    for (int i = 0; i < h; i++) {
        for (int j = 0; j < i; j++)
            putchar(' ');
        for (int k = 0; k < 2 * (h - i) - 1; k++)
            putchar(ch);
        putchar('\n');
    }
    for (int i = 1; i < h; i++) {
        for (int j = h - i - 1; j > 0; j--)
            putchar(' ');
        for (int k = 0; k < 2 * (i + 1) - 1; k++)
            putchar(ch);
        putchar('\n');
    }
    printf("%d", num - (2 * h * h - 1));
    return 0;
}
