#include <stdio.h>

int main(void)
{
    int N;
    if (scanf("%d", &N) != 1) return 0;
    if (N > 10000)
        printf("%d-%02d", N / 100, N % 100);
    else if (N / 100 < 22)
        printf("%d-%02d", N / 100 + 2000, N % 100);
    else
        printf("%d-%02d", N / 100 + 1900, N % 100);
    return 0;
}
