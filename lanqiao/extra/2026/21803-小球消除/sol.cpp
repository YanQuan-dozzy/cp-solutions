// 蓝桥 21803 小球消除（2026 国赛 Python B 组 I）
// 区间 DP：f[l][r]=消掉整段最少插入数；u[l][r]=整段消到只剩一球（留作外层三元组中间）的最少插入数。
// 三元组 a ? a；可任意位置插任意颜色球。N<=300，O(N^3)。
#include <bits/stdc++.h>
using namespace std;
static const int INF = 1e9;

int solveOne(const vector<int>& c) {
    int n = (int)c.size();
    static int f[302][302], u[302][302];
    for (int i = 0; i < n; ++i) { f[i][i] = 2; u[i][i] = 0; }
    for (int len = 2; len <= n; ++len)
        for (int l = 0; l + len - 1 < n; ++l) {
            int r = l + len - 1, best = INF;
            // 1. l 与后面同色的原球 j 配成一对「外层」，中间消到只剩中间球
            for (int j = l + 1; j <= r; ++j) {
                if (c[j] != c[l]) continue;
                int mid = (j == l + 1) ? 1 : u[l + 1][j - 1];
                int suf = (j < r) ? f[j + 1][r] : 0;
                best = min(best, mid + suf);
            }
            // 2. l 作外层，另一侧外层靠插入补足，m 为三元组中间球
            for (int m = l + 1; m <= r; ++m) {
                int left = (m > l + 1) ? f[l + 1][m - 1] : 0;
                int right = (m < r) ? f[m + 1][r] : 0;
                best = min(best, left + right + 1);
            }
            f[l][r] = best;
            int bu = INF;
            for (int m = l; m <= r; ++m) {
                int left = (m > l) ? f[l][m - 1] : 0;
                int right = (m < r) ? f[m + 1][r] : 0;
                bu = min(bu, left + right);
            }
            u[l][r] = bu;
        }
    return n ? f[0][n - 1] : 0;
}

int main() {
    int T;
    if (!(scanf("%d", &T) == 1)) return 0;
    while (T--) {
        int n, cc;
        scanf("%d %d", &n, &cc);
        vector<int> c(n);
        for (int i = 0; i < n; ++i) scanf("%d", &c[i]);
        printf("%d\n", solveOne(c));
    }
    return 0;
}
