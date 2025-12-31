// 蓝桥杯 2022 省赛 C/C++ A 组 E · 爬树的甲壳虫
//
// 题意：甲壳虫从高度 0 出发，每次尝试从高度 i-1 爬到 i 时有 p_i = x_i/y_i 的概率掉回树根，
//       求爬到高度 n 的期望时间（每次尝试耗时 1）。答案对 998244353 取模。
// 做法：设 dp[i] = 从树根爬到高度 i 的期望步数，E_i = 从高度 i-1 前进到 i 的期望步数。
//       E_i = 1 + p_i * (dp[i-1] + E_i)  =>  E_i = (1 + p_i*dp[i-1]) / (1-p_i)
//       故 dp[i] = dp[i-1] + E_i = (dp[i-1] + 1) / (1 - p_i) = (dp[i-1]+1) * y_i / (y_i - x_i)。
//       除法用费马小定理求逆元。
// 复杂度：O(n log MOD)。
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 998244353;

ll qpow(ll a, ll b) {
    ll r = 1;
    a %= MOD;
    while (b) {
        if (b & 1) r = r * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return r;
}

int main() {
    int n;
    scanf("%d", &n);
    ll dp = 0;
    for (int i = 0; i < n; ++i) {
        ll x, y;
        scanf("%lld %lld", &x, &y);
        // dp = (dp + 1) * y / (y - x)
        dp = (dp + 1) % MOD * (y % MOD) % MOD * qpow((y - x) % MOD, MOD - 2) % MOD;
    }
    printf("%lld\n", dp);
    return 0;
}
