/* 1009 Triple Inversions
 * 枚举中间元素 j：L[j] = 左边严格大于 a[j] 的个数，R[j] = 右边严格小于 a[j] 的个数，
 * 答案 = sum L[j]*R[j]。两遍树状数组，O(n log n)。
 */
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    int *a = (int *)malloc(sizeof(int) * (size_t)(n + 1));
    int *bit = (int *)calloc((size_t)(n + 2), sizeof(int));
    long long *L = (long long *)malloc(sizeof(long long) * (size_t)(n + 1));
    long long *R = (long long *)malloc(sizeof(long long) * (size_t)(n + 1));
    if (!a || !bit || !L || !R) return 0;

    for (int i = 1; i <= n; ++i) scanf("%d", &a[i]);

    /* 从左往右：L[j] = (j-1) - 已插入的 <= a[j] 的个数 */
    for (int j = 1; j <= n; ++j) {
        long long s = 0;
        for (int i = a[j]; i > 0; i -= i & (-i)) s += bit[i];
        L[j] = (long long)(j - 1) - s;
        for (int i = a[j]; i <= n; i += i & (-i)) ++bit[i];
    }

    /* 从右往左：R[j] = 已插入的 < a[j] 的个数 */
    for (int i = 0; i <= n; ++i) bit[i] = 0;
    for (int j = n; j >= 1; --j) {
        long long s = 0;
        for (int i = a[j] - 1; i > 0; i -= i & (-i)) s += bit[i];
        R[j] = s;
        for (int i = a[j]; i <= n; i += i & (-i)) ++bit[i];
    }

    long long ans = 0;
    for (int j = 1; j <= n; ++j) ans += L[j] * R[j];
    printf("%lld\n", ans);

    free(a); free(bit); free(L); free(R);
    return 0;
}
