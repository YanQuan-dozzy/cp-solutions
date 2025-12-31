#include <stdio.h>

int main(void)
{
    int i, n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (i = 0; i < n; i++) {
        float price;
        if (scanf("%f", &price) != 1) return 0;
        if (price < m)
            printf("On Sale! %.1f\n", price);
    }
    return 0;
}
