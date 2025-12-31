#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int a1, a2, n;
    if (scanf("%d %d %d", &a1, &a2, &n) != 3) return 0;

    int cap = 2 * n + 10;
    int *seq = (int *)malloc(sizeof(int) * (size_t)cap);
    if (!seq) return 0;
    int sz = 0;
    seq[sz++] = a1;
    seq[sz++] = a2;

    for (int i = 0; sz < n; ++i) {
        int product = seq[i] * seq[i + 1];
        if (product < 10) {
            seq[sz++] = product;
        } else {
            seq[sz++] = product / 10;
            seq[sz++] = product % 10;
        }
    }

    for (int i = 0; i < n; ++i) {
        if (i > 0) putchar(' ');
        printf("%d", seq[i]);
    }
    putchar('\n');
    free(seq);
    return 0;
}
