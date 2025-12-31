// 蓝桥杯 2026 省赛 研究生组 · T · 抽奖活动
//
// 题意：n 个小球排成一排，第 i 个写 a_i。每次可取走满足「右侧剩余个数 R>0 且左侧剩余个数 L
//       是 R 的整数倍」的小球，最多取 k 次，求取走小球的最大数值和。
// 做法：n <= 20，状压 DP。dp[mask] = 恰好取走 mask 这些球时的最大和。
//       从 mask 出发时剩余长度 L = n - popcount(mask)，某球位置 i（1 起）等于它前面剩余球数 +1，
//       判定 R = L - i > 0 且 (i-1) % R == 0 即可转移。
// 复杂度：O(2^n * n)
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    if (scanf("%d %d", &n, &k) != 2) return 0;
    vector<int> a(n);
    for (auto& x : a) scanf("%d", &x);
    const int FULL = 1 << n;
    vector<int> dp(FULL, -1), pc(FULL, 0);
    for (int mask = 1; mask < FULL; ++mask) pc[mask] = pc[mask >> 1] + (mask & 1);
    dp[0] = 0;
    int ans = 0;
    for (int mask = 0; mask < FULL; ++mask) {
        if (dp[mask] < 0) continue;
        if (pc[mask] <= k) ans = max(ans, dp[mask]);
        int L = n - pc[mask];
        for (int b = 0; b < n; ++b) {
            if (mask >> b & 1) continue;
            int i = (b - pc[mask & ((1 << b) - 1)]) + 1;    // 当前是第 i 个（左侧剩余 + 1）
            int R = L - i;
            if (R <= 0) continue;
            if ((i - 1) % R != 0) continue;
            int nm = mask | (1 << b);
            dp[nm] = max(dp[nm], dp[mask] + a[b]);
        }
    }
    printf("%d\n", ans);
    return 0;
}
