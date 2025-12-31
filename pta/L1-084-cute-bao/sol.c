#include <stdio.h>

int main(void)
{
    int n, m, t = 1;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 1; i <= n + m; i++) {
        t = 1;
        for (int j = 1; j <= i; j++)
            t = t * j;
    }
    printf("%d", t);
    return 0;
}
