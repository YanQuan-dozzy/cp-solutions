#include <stdio.h>

int main(void)
{
    int n;
    if (scanf("%d", &n) != 1)
        return 0;

    int s = 1, sum = 0;
    for (int i = 1; i <= n; i++) {
        s = s * i;
        sum = sum + s;
    }
    printf("%d", sum);
    return 0;
}
