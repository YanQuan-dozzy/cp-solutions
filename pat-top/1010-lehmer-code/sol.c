/* 1010 Lehmer Code
 * 从右往左扫描，树状数组维护右侧已出现元素的名次；L_i = query(rank_i - 1)。
 * 名次由 sort + 二分（lower_bound）离散化得到。O(n log n)。
 */
#include <stdio.h>
#include <stdlib.h>

static int cmp_ll(const void *pa, const void *pb) {
    long long a = *(const long long *)pa;
    long long b = *(const long long *)pb;
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

int main(void) {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    long long *a = (long long *)malloc(sizeof(long long) * (size_t)(n > 0 ? n : 1));
    long long *vals = (long long *)malloc(sizeof(long long) * (size_t)(n > 0 ? n : 1));
    int *rank = (int *)malloc(sizeof(int) * (size_t)(n > 0 ? n : 1));
    int *tree = (int *)calloc((size_t)(n + 1), sizeof(int));
    int *L = (int *)malloc(sizeof(int) * (size_t)(n > 0 ? n : 1));
    if (!a || !vals || !rank || !tree || !L) return 0;

    for (int i = 0; i < n; ++i) {
        scanf("%lld", &a[i]);
        vals[i] = a[i];
    }
    qsort(vals, (size_t)n, sizeof(long long), cmp_ll);

    for (int i = 0; i < n; ++i) {
        int lo = 0, hi = n;              /* 第一个 >= a[i] 的下标 */
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (vals[mid] < a[i]) lo = mid + 1;
            else hi = mid;
        }
        rank[i] = lo + 1;
    }

    for (int i = n - 1; i >= 0; --i) {
        int s = 0;
        for (int k = rank[i] - 1; k > 0; k -= k & (-k)) s += tree[k];
        L[i] = s;
        for (int k = rank[i]; k <= n; k += k & (-k)) ++tree[k];
    }

    for (int i = 0; i < n; ++i)
        printf("%d%c", L[i], i + 1 == n ? '\n' : ' ');

    free(a); free(vals); free(rank); free(tree); free(L);
    return 0;
}
