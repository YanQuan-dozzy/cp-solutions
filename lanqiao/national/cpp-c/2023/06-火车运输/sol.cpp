// 蓝桥杯 2023 国赛 C/C++ C 组 · F · 火车运输
// 题意：两件不可分割的钢材分别装入两节载重 A、B 的车厢，求一次最多运走的总重量。
// 做法：二维 0/1 背包。dp[a][b] 表示车厢 1 装 a、车厢 2 装 b 是否可达；
//       每件钢材可放车厢 1（a+w）或车厢 2（b+w）。用 bitset 按行压缩转移。
// 复杂度 O(N·A·B/64)，N ≤ 200，A,B ≤ 1000。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, A, B;
    cin >> N >> A >> B;
    vector<int> w(N);
    for (auto &x : w) cin >> x;

    vector<bitset<1001>> dp(A + 1);
    dp[0][0] = 1;

    for (int x : w) {
        vector<bitset<1001>> ndp = dp;  // 基于旧状态转移，避免同一件钢材被用两次
        for (int a = 0; a <= A; ++a) {
            if (a >= x) ndp[a] |= dp[a - x];   // 放入车厢 1
            ndp[a] |= dp[a] << x;              // 放入车厢 2
        }
        dp = move(ndp);
    }

    int ans = 0;
    for (int a = 0; a <= A; ++a) {
        for (int b = 0; b <= B; ++b) {
            if (dp[a][b]) ans = max(ans, a + b);
        }
    }
    cout << ans << "\n";
    return 0;
}
