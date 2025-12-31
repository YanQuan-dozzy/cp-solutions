/* L2-005 集合相似度：每组先排序去重，查询时归并求交集 */
#include <stdio.h>
#include <stdlib.h>

static int cmpInt(const void *pa, const void *pb) {
    int a = *(const int *)pa, b = *(const int *)pb;
    return (a > b) - (a < b);
}

int main(void) {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    int *cnt = (int *)malloc(sizeof(int) * (size_t)n);
    int **sets = (int **)malloc(sizeof(int *) * (size_t)n);

    for (int i = 0; i < n; ++i) {
        int m;
        scanf("%d", &m);
        int *arr = (int *)malloc(sizeof(int) * (size_t)(m > 0 ? m : 1));
        for (int j = 0; j < m; ++j) scanf("%d", &arr[j]);
        qsort(arr, (size_t)m, sizeof(int), cmpInt);
        int u = 0;
        for (int j = 0; j < m; ++j)
            if (j == 0 || arr[j] != arr[u - 1]) arr[u++] = arr[j];
        sets[i] = arr;
        cnt[i] = u;
    }

    int k;
    scanf("%d", &k);
    while (k--) {
        int x, y;
        scanf("%d %d", &x, &y);
        --x;
        --y;
        int i = 0, j = 0;
        long long nc = 0;
        int *A = sets[x], *B = sets[y];
        while (i < cnt[x] && j < cnt[y]) {
            if (A[i] == B[j]) {
                ++nc;
                ++i;
                ++j;
            } else if (A[i] < B[j]) {
                ++i;
            } else {
                ++j;
            }
        }
        long long nt = (long long)cnt[x] + (long long)cnt[y] - nc;
        printf("%.2f%%\n", 100.0 * (double)nc / (double)nt);
    }
    return 0;
}
