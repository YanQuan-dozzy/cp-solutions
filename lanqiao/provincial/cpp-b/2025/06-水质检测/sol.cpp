// 蓝桥杯 2025 省赛 C/C++ B 组 · F · 水质检测
// 2×n 网格上补最少的格子，把所有已有检测器连成一个连通块。
// 逐列 DP，列的填充状态 t∈{1 只上,2 只下,3 上下都有}：同列上下相邻，"两格都有"必然连通，
// 所以任一前缀只需保证已填格构成一个与当前列相连的连通块；跨列连通要求两列在同一行都有格子。
// 另记两个收尾状态：empty（此前全空，可以在后面新起一块）、done（连通块已闭合，后面必须全空）。
// 复杂度 O(n)。
#include <bits/stdc++.h>
using namespace std;
const int INF = 1e9;

int main() {
    static char s0[1000005], s1[1000005];
    if (scanf("%s", s0) != 1) return 0;
    if (scanf("%s", s1) != 1) return 0;
    int n0 = (int)strlen(s0), n1 = (int)strlen(s1);
    int n = n0 < n1 ? n0 : n1;

    int dp[4] = {INF, INF, INF, INF};  // dp[t]：当前列已填成 t，且全部已填格连成一块
    int emptyc = 0;                    // 此前所有列全空
    int done = INF;                    // 连通块已闭合（后面不许再有格子）
    for (int i = 0; i < n; ++i) {
        int e = 0;
        if (s0[i] == '#') e |= 1;
        if (s1[i] == '#') e |= 2;
        int ndp[4] = {INF, INF, INF, INF};
        int nempty = (e == 0) ? emptyc : INF;
        for (int t = 1; t < 4; ++t) {
            if ((t & e) != e) continue;                 // 已有的 # 必须保留
            int cost = __builtin_popcount((unsigned)t) - __builtin_popcount((unsigned)e);
            if (emptyc < INF) ndp[t] = min(ndp[t], emptyc + cost);   // 在此列新起一块
            for (int p = 1; p < 4; ++p)
                if (dp[p] < INF && (p & t)) ndp[t] = min(ndp[t], dp[p] + cost);  // 同行延伸
        }
        int ndone = (e == 0) ? done : INF;              // 已闭合则本列必须全空
        if (e == 0) {
            if (emptyc < INF) ndone = min(ndone, emptyc);   // 空到此处也算收尾
            for (int p = 1; p < 4; ++p) if (dp[p] < INF) ndone = min(ndone, dp[p]);  // 连通块在本列收尾
        }
        for (int t = 1; t < 4; ++t) dp[t] = ndp[t];
        emptyc = nempty;
        done = ndone;
    }
    int ans = done;
    for (int t = 1; t < 4; ++t) ans = min(ans, dp[t]);
    ans = min(ans, emptyc);            // 全场没有检测器，需要 0 个
    printf("%d\n", ans);
    return 0;
}
