// 蓝桥杯 2021 省赛 C/C++ A 组 · J · 分果果
// 题意：把长度 n 的序列分成 m 段连续的非空区间（每包糖至少给一个小朋友），同一包糖可被复制一份，
//       即一个位置最多属于两个小朋友；求「最大区间和 - 最小区间和」的最小值。
// 做法：枚举最小区间和 minw（每个位置最多算两次，故 minw <= 2*sum/m），
//       用 DP 求该 minw 下最小的最大区间和：f[i][j][k] 表示已分出 i 段、最后一段的右端点为 j、
//       已用两份的位置边界为 k 时，最大区间和的最小值；三类转移（枚举 j 单调 + 单调栈优化）后
//       答案为 min(minw) { f[m][n][n] - minw }。
// 复杂度：O(sum * n^2) 级别（sum = 总重量）。
#include <bits/stdc++.h>
using namespace std;
const int M = 51, N = 101, INF = 0x3f3f3f3f;
int n, m, pre[N], f[M][N][N], st[N];

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 1; i <= n; ++i) {
        scanf("%d", &pre[i]);
        pre[i] += pre[i - 1];
    }
    int ans = INT_MAX;
    for (int minw = 1; minw <= 2 * pre[n] / m; ++minw) {
        memset(f, 0x3f, sizeof f);
        f[0][0][0] = minw;
        for (int i = 1; i <= m; ++i)
            for (int j = 0; j <= n; ++j) {
                int top = 0, p = 0, pst = 1;
                for (int k = j; k <= n; ++k) {
                    if (j > 0) f[i][j][k] = f[i][j - 1][k];   // 上一段右端点不超过 j
                    // 把可行的起点 p 压入单调栈：新的区间为 (p, k]
                    while (pre[k] - pre[p] >= minw) {
                        if (p >= j) {
                            while (top && f[i - 1][j][p] <= f[i - 1][j][st[top]]) --top;
                            st[++top] = p;
                        }
                        ++p;
                    }
                    if (top) {
                        pst = min(pst, top);
                        while (pst < top && f[i - 1][j][st[pst + 1]] < pre[k] - pre[st[pst + 1]]) ++pst;
                        while (pst > 1 && f[i - 1][j][st[pst]] > pre[k] - pre[st[pst]]) --pst;
                        f[i][j][k] = min(f[i][j][k], max(f[i - 1][j][st[pst]], pre[k] - pre[st[pst]]));
                        if (pst < top)
                            f[i][j][k] = min(f[i][j][k], max(f[i - 1][j][st[pst + 1]], pre[k] - pre[st[pst + 1]]));
                    }
                    int pp = min(p - 1, j);                  // 新区间与上一段重叠
                    if (pp >= 0) f[i][j][k] = min(f[i][j][k], max(f[i - 1][pp][j], pre[k] - pre[pp]));
                }
            }
        ans = min(ans, f[m][n][n] - minw);
    }
    printf("%d\n", ans);
    return 0;
}
