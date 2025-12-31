// 蓝桥杯 2023 国赛 研究生组 · O · 火车运输
// 题意：两节车厢载重上限 A、B，每件钢材不可分割，求一次最多能运走的总重量。
// 做法：二维背包 DP，dp[x][y] 表示车厢 1 装 x、车厢 2 装 y 是否可达；
//       每件钢材可放入车厢 1、车厢 2 或不运，最后取可达的 x+y 最大值。
// 复杂度：O(N*A*B)，用 bitset 按行压位；A,B ≤ 1000，N ≤ 200。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, A, B;
    cin >> N >> A >> B;

    // dp[x] 的第 y 位表示 (x, y) 可达
    vector<bitset<1001>> dp(A + 1);
    dp[0][0] = 1;

    for (int i = 0; i < N; ++i) {
        int w;
        cin >> w;
        vector<bitset<1001>> ndp = dp;  // 不运这件
        for (int x = 0; x <= A; ++x) {
            if (dp[x].none()) continue;
            if (x + w <= A) ndp[x + w] |= dp[x];              // 放入车厢 1
            ndp[x] |= (dp[x] << w);                           // 放入车厢 2
        }
        dp.swap(ndp);
    }

    long long ans = 0;
    for (int x = 0; x <= A; ++x) {
        for (int y = 0; y <= B; ++y) {
            if (dp[x][y]) ans = max(ans, (long long)x + y);
        }
    }
    cout << ans << "\n";
    return 0;
}
