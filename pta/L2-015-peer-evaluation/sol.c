/* L2-015 互评成绩：去掉最高最低求平均，取最高的 M 个升序输出 */
#include <stdio.h>
#include <stdlib.h>

static double *sc;

static int cmpDesc(const void *pa, const void *pb) {
    double a = *(const double *)pa, b = *(const double *)pb;
    if (a > b) return -1;
    if (a < b) return 1;
    return 0;
}

static int cmpAsc(const void *pa, const void *pb) {
    double a = *(const double *)pa, b = *(const double *)pb;
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

int main(void) {
    int N, K, M;
    if (scanf("%d %d %d", &N, &K, &M) != 3) return 0;

    sc = (double *)malloc(sizeof(double) * (size_t)N);

    for (int i = 0; i < N; ++i) {
        int sum = 0, mx = 0, mn = 100;
        for (int j = 0; j < K; ++j) {
            int x;
            scanf("%d", &x);
            sum += x;
            if (x > mx) mx = x;
            if (x < mn) mn = x;
        }
        sc[i] = (sum - mx - mn) * 1.0 / (K - 2);
    }

    qsort(sc, (size_t)N, sizeof(double), cmpDesc);
    if (M > N) M = N;
    qsort(sc, (size_t)M, sizeof(double), cmpAsc);

    for (int i = 0; i < M; ++i) {
        if (i) putchar(' ');
        printf("%.3f", sc[i]);
    }
    putchar('\n');
    return 0;
}
