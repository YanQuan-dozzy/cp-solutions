/* 1007 Red-black Tree
 * 按黑高 B 分层计数。f[h][n]：黑高 h、n 个内部结点的子树数（根色任意）。
 *   h = 1: NULL 1 种、单个红结点 1 种
 *   h >= 2: 黑根 b = f[h-1] 自卷积（补一个根结点）
 *           红根 r = b 自卷积（红根孩子必黑，黑高不变）
 *            f[h] = b + r
 * 整树根必黑 => 答案 = sum_{h>=2} b[h][N]。
 * 复杂度 O(N^2 log N)。
 */
#include <stdio.h>

#define MAXN 505
#define MOD 1000000007LL

static long long f[MAXN], A[MAXN], nf[MAXN];

int main(void) {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    for (int i = 0; i <= n; ++i) f[i] = 0;
    f[0] = 1;               /* NULL 空子树 (B = 1) */
    if (n >= 1) f[1] = 1;   /* 单个红结点 (孩子是 NULL, B = 1) */

    long long ans = 0;
    while (1) {
        int any = 0;
        for (int m = 1; m <= n; ++m) {
            long long s = 0;
            for (int i = 0; i < m; ++i)
                s = (s + f[i] * f[m - 1 - i]) % MOD;
            A[m] = s;
            if (s) any = 1;
        }
        if (!any) break;                    /* 更高黑高必为 0 */

        ans = (ans + A[n]) % MOD;           /* 根为黑、整树恰 n 结点 */

        for (int m = 1; m <= n; ++m) {
            long long s = 0;
            for (int i = 1; i < m; ++i)
                s = (s + A[i] * A[m - 1 - i]) % MOD;
            nf[m] = (A[m] + s) % MOD;
        }
        for (int m = 1; m <= n; ++m) f[m] = nf[m];
        f[0] = 0;
    }

    printf("%lld\n", ans);
    return 0;
}
