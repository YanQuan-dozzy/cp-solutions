#include <stdio.h>
#include <stdlib.h>

static int cmp_int(const void *pa, const void *pb) {
    int a = *(const int *)pa, b = *(const int *)pb;
    return (a > b) - (a < b);
}

int main(void) {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;

    int *a = (int *)malloc(sizeof(int) * (size_t)(N > 0 ? N : 1));
    int n = 0;
    for (int i = 0; i < N; ++i) {
        int x;
        if (scanf("%d", &x) != 1) break;
        if (x <= M) a[n++] = x;          /* 面值大于 M 的硬币不可能使用 */
    }
    qsort(a, (size_t)n, sizeof(int), cmp_int);

    int W = M + 1;
    unsigned char *f = (unsigned char *)calloc((size_t)(n + 1) * (size_t)W, 1);
    f[(size_t)n * W + 0] = 1;            /* f[i][j]：只用 a[i..n-1] 能否凑出 j */

    for (int i = n - 1; i >= 0; --i) {
        size_t cur = (size_t)i * W, nxt = cur + (size_t)W;
        int ai = a[i];
        for (int j = 0; j <= M; ++j) {
            unsigned char v = f[nxt + j];
            if (!v && j >= ai) v = f[nxt + (j - ai)];
            f[cur + j] = v;
        }
    }

    if (!f[M]) {                         /* f[0][M] */
        puts("No Solution");
        return 0;
    }

    int *res = (int *)malloc(sizeof(int) * (size_t)(n > 0 ? n : 1));
    int cnt = 0, rem = M;
    for (int i = 0; i < n && rem > 0; ++i) {
        if (a[i] <= rem && f[(size_t)(i + 1) * W + (rem - a[i])]) {
            res[cnt++] = a[i];
            rem -= a[i];
        }
    }

    for (int i = 0; i < cnt; ++i) {
        if (i) printf(" ");
        printf("%d", res[i]);
    }
    printf("\n");

    free(a); free(f); free(res);
    return 0;
}
