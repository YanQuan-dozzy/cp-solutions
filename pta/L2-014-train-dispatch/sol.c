/* L2-014 列车调度：等价于求最长递增子序列长度（耐心排序，tails 数组 + 二分） */
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    int *tails = (int *)malloc(sizeof(int) * (size_t)(n > 0 ? n : 1));
    int len = 0;

    for (int i = 0; i < n; ++i) {
        int x;
        scanf("%d", &x);
        /* 第一个 >= x 的位置 */
        int lo = 0, hi = len;
        while (lo < hi) {
            int mid = (lo + hi) >> 1;
            if (tails[mid] < x) lo = mid + 1;
            else hi = mid;
        }
        if (lo == len) tails[len++] = x;
        else tails[lo] = x;
    }

    printf("%d\n", len);
    return 0;
}
