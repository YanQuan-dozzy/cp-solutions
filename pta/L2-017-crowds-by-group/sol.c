/* L2-017 人以群分：排序后前后两半求和 */
#include <stdio.h>
#include <stdlib.h>

static int a[100005];

static int cmp(const void *pa, const void *pb) {
    int x = *(const int *)pa, y = *(const int *)pb;
    return (x > y) - (x < y);
}

int main(void) {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    for (int i = 0; i < N; ++i) scanf("%d", &a[i]);

    qsort(a, (size_t)N, sizeof(int), cmp);

    int n2 = N / 2;
    int n1 = N - n2;

    long long sumLow = 0, sumHigh = 0;
    for (int i = 0; i < n2; ++i) sumLow += a[i];
    for (int i = n2; i < N; ++i) sumHigh += a[i];

    printf("Outgoing #: %d\n", n1);
    printf("Introverted #: %d\n", n2);
    printf("Diff = %lld\n", sumHigh - sumLow);
    return 0;
}
