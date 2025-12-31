// 蓝桥杯 2024 省赛 研究生组 · D · 吊坠
//
// 题意：n 个长度 m 的环形字符串，连接两个字符串的边权 = 它们的最长公共子串长度
//       （可循环移位对齐，不能翻转）。用 n-1 条边把所有串连成一个整体，求最大边权和。
// 做法：两两求环形最长公共子串，再做最大生成树（Prim）。
//       环形 LCS：把两个串都复制一倍（长 2m），做经典 O(m^2) 公共子串 DP，答案截到 m。
// 复杂度：O(n^2 m^2 + n^2)
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<string> s(n);
    char buf[128];
    for (int i = 0; i < n; ++i) {
        scanf("%s", buf);
        s[i] = string(buf) + string(buf);      // 复制一倍，覆盖所有循环移位
    }
    vector<vector<int>> w(n, vector<int>(n, 0));
    vector<int> dp(2 * m + 1, 0), ndp(2 * m + 1, 0);
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            fill(dp.begin(), dp.end(), 0);
            int best = 0;
            for (int a = 1; a <= 2 * m; ++a) {
                ndp[0] = 0;
                for (int b = 1; b <= 2 * m; ++b) {
                    if (s[i][a - 1] == s[j][b - 1]) {
                        ndp[b] = min(dp[b - 1] + 1, m);   // 截到 m，避免“绕两圈”
                        best = max(best, ndp[b]);
                    } else {
                        ndp[b] = 0;
                    }
                }
                dp.swap(ndp);
            }
            w[i][j] = w[j][i] = best;
        }
    }
    // 最大生成树（Prim）
    vector<int> best(n, 0);
    vector<char> used(n, 0);
    best[0] = 0;
    int ans = 0;
    for (int it = 0; it < n; ++it) {
        int v = -1;
        for (int i = 0; i < n; ++i)
            if (!used[i] && (v < 0 || best[i] > best[v])) v = i;
        used[v] = 1;
        if (it > 0) ans += best[v];
        for (int i = 0; i < n; ++i)
            if (!used[i] && w[v][i] > best[i]) best[i] = w[v][i];
    }
    printf("%d\n", ans);
    return 0;
}
