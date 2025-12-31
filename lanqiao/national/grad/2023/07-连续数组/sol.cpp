// 蓝桥杯 2023 国赛 研究生组 · G · 连续数组
// 题意：统计 1..N 的排列中，相邻元素关系与给定 0/1 序列一致的方案数
//       （1 表示后一个 = 前一个 +1，0 表示不等于 +1）。
// 做法：状压 DP，dp[mask][last] 表示已选集合 mask、末位为 last 的方案数；
//       按当前长度对应的关系决定能否追加 x。
// 复杂度：O(2^N · N^2)，N ≤ 15；答案用 long long。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<int> rel(N - 1);
    for (int &x : rel) cin >> x;

    int full = (1 << N) - 1;
    vector<vector<long long>> dp(1 << N, vector<long long>(N, 0));
    for (int i = 0; i < N; ++i) dp[1 << i][i] = 1;

    for (int mask = 0; mask <= full; ++mask) {
        int len = __builtin_popcount(mask);
        if (len == N) continue;
        for (int last = 0; last < N; ++last) {
            if (!(mask & (1 << last)) || dp[mask][last] == 0) continue;
            for (int x = 0; x < N; ++x) {
                if (mask & (1 << x)) continue;
                bool ok = rel[len - 1] == 1 ? (x == last + 1) : (x != last + 1);
                if (ok) dp[mask | (1 << x)][x] += dp[mask][last];
            }
        }
    }

    long long ans = 0;
    for (int i = 0; i < N; ++i) ans += dp[full][i];
    cout << ans << "\n";
    return 0;
}
