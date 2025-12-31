// 蓝桥杯 2023 省赛 C/C++ B 组 D · 飞机降落
//
// 题意：N 架飞机，第 i 架可在 [T_i, T_i + D_i] 内开始降落，降落到完成需 L_i，跑道同一时刻只能一架飞机，
//   完成后下一架可立即开始；问是否存在一种降落顺序使全部安全降落。
// 做法：状压 DP。dp[mask] = 已落完 mask 中飞机时的最早完成时刻（不可行记 INF），
//   转移时枚举下一架 j：st = max(dp[mask], T_j)，若 st <= T_j + D_j 则 dp[mask | 1<<j] 可取 st + L_j。
//   复杂度 O(2^N * N) 每组。答案为 dp[全 1] 有限则 YES。
#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n;
        scanf("%d", &n);
        vector<long long> t(n), d(n), l(n);
        for (int i = 0; i < n; ++i) scanf("%lld %lld %lld", &t[i], &d[i], &l[i]);

        const long long INF = LLONG_MAX / 4;
        vector<long long> dp(1 << n, INF);
        dp[0] = 0;
        for (int mask = 0; mask < (1 << n); ++mask) {
            if (dp[mask] == INF) continue;
            for (int j = 0; j < n; ++j) {
                if (mask >> j & 1) continue;
                long long st = max(dp[mask], t[j]);      // 完成前一架后才能开始，且不能早于到达
                if (st > t[j] + d[j]) continue;          // 油料耗尽仍无法开始降落
                int nm = mask | 1 << j;
                dp[nm] = min(dp[nm], st + l[j]);
            }
        }
        puts(dp[(1 << n) - 1] < INF ? "YES" : "NO");
    }
    return 0;
}
