#include <stdio.h>

int main(void)
{
    int n;
    if (scanf("%d", &n) != 1)
        return 0;
    int v = 1;
    for (int i = 1; i <= n; i++)
        v = v * 2;
    printf("2^%d = %d", n, v);
    return 0;
}
