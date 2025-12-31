// 蓝桥杯 2024 国赛 C/C++ C 组 · H · 循环位运算
// 洛谷 P12316  https://www.luogu.com.cn/problem/P12316
// 题意：共 m 次循环左移操作（可分配给任意数），求操作后所有数之和的最大值。
// 做法：每个数旋转 k 次（0≤k≤31，32 次回到原值）得到一个状态；以「旋转次数」为费用、
//       「相对原值的增益」为价值做多重选择背包。dp[j] 表示用 j 次操作能取得的最大增益。
// 复杂度 O(n·m·32)，n,m ≤ 1000。
#include <bits/stdc++.h>
using namespace std;

uint32_t rol(uint32_t x, int k) {
    k %= 32;
    if (k == 0) return x;
    return (x << k) | (x >> (32 - k));
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<uint32_t> a(n);
    long long base = 0;
    for (auto &x : a) { cin >> x; base += x; }

    const long long NEG = LLONG_MIN / 4;
    vector<long long> dp(m + 1, 0);  // 不旋转增益为 0

    for (int i = 0; i < n; ++i) {
        vector<long long> gain(32, 0);
        uint32_t cur = a[i];
        for (int k = 1; k < 32; ++k) {
            cur = rol(cur, 1);
            gain[k] = (long long)cur - (long long)a[i];
        }
        vector<long long> ndp = dp;
        for (int k = 1; k < 32 && k <= m; ++k) {
            for (int j = k; j <= m; ++j) {
                ndp[j] = max(ndp[j], dp[j - k] + gain[k]);
            }
        }
        dp = move(ndp);
    }

    long long best = 0;
    for (int j = 0; j <= m; ++j) best = max(best, dp[j]);
    cout << base + best << "\n";
    return 0;
}
