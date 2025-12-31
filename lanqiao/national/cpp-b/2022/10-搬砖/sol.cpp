// 蓝桥杯 2022 国赛 C/C++ B 组 · J · 搬砖
// 题意：选若干砖从上到下堆塔，每块砖上面所有砖的重量和 ≤ 它自身的价值，求最大总价值。
// 做法：交换论证可得最优堆法按 w+v 从小到大自上而下排列；再做 0/1 背包。
//       dp[j]：已选砖总重量为 j 时的最大价值；加入砖 (w,v) 时要求 v ≥ j-w（上面重量和）。
// 复杂度：排序 O(n log n)，背包 O(n·W)，W=n·20≤20000；n≤1000。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<pair<int, int>> brick(n);
    int maxW = 0;
    for (int i = 0; i < n; i++) {
        cin >> brick[i].first >> brick[i].second;
        maxW += brick[i].first;
    }

    sort(brick.begin(), brick.end(), [](const pair<int, int> &a, const pair<int, int> &b) {
        return a.first + a.second < b.first + b.second;
    });

    vector<long long> dp(maxW + 1, 0);
    for (auto [w, v] : brick) {
        for (int j = maxW; j >= w; j--) {
            if (v >= j - w) dp[j] = max(dp[j], dp[j - w] + v);
        }
    }

    long long ans = 0;
    for (int j = 0; j <= maxW; j++) ans = max(ans, dp[j]);
    cout << ans << "\n";
    return 0;
}
