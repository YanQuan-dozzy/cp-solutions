// 蓝桥杯 2023 国赛 C/C++ C 组 · E · 2023
// 题意：n 位十进制整数（允许前导 0）中，恰好出现 m 个子串 "2023" 的个数，mod 998244353。
// 做法：KMP 自动机 DP。先求模式串 "2023" 的失配数组 fail；dp[k][s] 表示已处理前缀、
//       已出现 k 次、当前匹配状态 s 的方案数；逐位追加数字，按 KMP 转移，命中完整匹配则 k+1。
// 复杂度 O(n·m·4·10)。
#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;
const string W = "2023";

int fail[4];

// 由当前匹配状态 s、追加数字 d，求下一状态
int nextState(int s, int d) {
    while (s > 0 && W[s] - '0' != d) s = fail[s - 1];
    if (W[s] - '0' == d) ++s;
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    // 计算失配数组
    for (int i = 1; i < 4; ++i) {
        int j = fail[i - 1];
        while (j > 0 && W[i] != W[j]) j = fail[j - 1];
        if (W[i] == W[j]) ++j;
        fail[i] = j;
    }

    vector<array<long long, 4>> dp(m + 1), ndp(m + 1);
    dp[0][0] = 1;

    for (int pos = 0; pos < n; ++pos) {
        for (auto &x : ndp) x.fill(0);
        for (int k = 0; k <= m; ++k) {
            for (int s = 0; s < 4; ++s) {
                long long v = dp[k][s];
                if (!v) continue;
                for (int d = 0; d <= 9; ++d) {
                    int ns = nextState(s, d);
                    int nk = k;
                    if (ns == 4) { ns = 0; ++nk; }
                    if (nk <= m) ndp[nk][ns] = (ndp[nk][ns] + v) % MOD;
                }
            }
        }
        dp.swap(ndp);
    }

    long long ans = 0;
    for (int s = 0; s < 4; ++s) ans = (ans + dp[m][s]) % MOD;
    cout << ans << "\n";
    return 0;
}
