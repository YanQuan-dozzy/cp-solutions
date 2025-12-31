#include <stdio.h>

int main(void)
{
    int n, k, m;
    if (scanf("%d %d %d", &n, &k, &m) != 3) return 0;
    printf("%d", n - m * k);
    return 0;
}
