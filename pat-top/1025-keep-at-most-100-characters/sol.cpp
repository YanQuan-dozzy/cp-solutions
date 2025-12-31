#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 1000000007LL;
const int LIM = 100;

// dp[k]  = 当前前缀中「长度为 k 的不同子序列」个数
// last[c][k] = 上一次出现字符 c 之前（不含该次）的 dp[k]，用于去重
int main() {
    string s;
    if (!(cin >> s)) return 0;

    vector<ll> dp(LIM + 1, 0);
    dp[0] = 1;
    vector<array<ll, LIM + 1>> last(26);
    for (auto& a : last) a.fill(0);

    for (char ch : s) {
        int c = ch - 'a';
        vector<ll> ndp = dp;
        for (int k = 1; k <= LIM; ++k) {
            ll v = (dp[k] + dp[k - 1] - last[c][k - 1]) % MOD;
            if (v < 0) v += MOD;
            ndp[k] = v;
        }
        for (int k = 0; k <= LIM; ++k) last[c][k] = dp[k];   // k = 0 也要记（dp[0] 恒为 1）
        dp.swap(ndp);
    }

    ll ans = 0;
    for (int k = 1; k <= LIM; ++k) ans = (ans + dp[k]) % MOD;
    printf("%lld\n", ans % MOD);
    return 0;
}
