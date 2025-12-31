// 蓝桥杯 2024 国赛 研究生组 · N · 循环位运算
// 32 位循环左移；每个数转 0..31 次后值进入周期，满 32 次净增益为 0。
// 以“操作次数”为背包容量做 DP：每个数选择转 k 次（0≤k≤31），取增益最大分配。
// 复杂度 O(n · m · 31)，n,m ≤ 1000。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<uint32_t> a(n);
    long long base = 0;
    for (int i = 0; i < n; ++i) {
        unsigned long long x;
        cin >> x;
        a[i] = (uint32_t)x;
        base += (uint32_t)x;
    }

    vector<long long> dp(m + 1, 0);  // dp[j]：用 j 次操作能得到的最大增益

    for (int i = 0; i < n; ++i) {
        uint32_t x = a[i];
        uint32_t val[32];
        val[0] = x;
        for (int k = 1; k < 32; ++k) {
            val[k] = (x << k) | (x >> (32 - k));
        }

        vector<long long> ndp = dp;  // 该数不旋转
        for (int k = 1; k <= min(31, m); ++k) {
            long long gain = (long long)val[k] - (long long)val[0];
            for (int j = k; j <= m; ++j) {
                ndp[j] = max(ndp[j], dp[j - k] + gain);
            }
        }
        dp.swap(ndp);
    }

    cout << base + dp[m] << "\n";
    return 0;
}
