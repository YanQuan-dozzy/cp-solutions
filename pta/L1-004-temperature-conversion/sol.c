#include <stdio.h>

int main(void)
{
    int f;
    if (scanf("%d", &f) != 1)
        return 0;
    printf("Celsius = %d", 5 * (f - 32) / 9);
    return 0;
}
