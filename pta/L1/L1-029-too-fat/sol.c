#include <stdio.h>

int main(void)
{
    int h;
    if (scanf("%d", &h) != 1)
        return 0;
    float v = ((h - 100) * 0.9) * 2;
    printf("%.1f", v);
    return 0;
}
