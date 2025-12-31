// 蓝桥杯 2026 国赛 C/C++ B 组 · J · 运动会【疑似错题】
// 组别：C/C++ B 组
// 洛谷 P16802  https://www.luogu.com.cn/problem/P16802
// 题意：N 个班级，第 i 班有 a_i 名互不相同的学生；选 M 人，每班入选人数不超过 K。
//       两方案不同当且仅当被选学生不同，方案数对 998244353 取模。
// 做法：每班选 x 人的方案数为组合数 C(a_i, x)（学生互不相同）；
//       做背包 DP：dp[j] 为前若干个班共选 j 人的方案数，
//       转移 ndp[j] = Σ_{x=0}^{min(K,a_i,j)} dp[j-x]·C(a_i, x)。
// 注意：本题在评测页被标注为“疑似错题”——题面数据范围（N,M,K,a_i ≤ 50000）下
//       不存在低于 O(N² log N) 的已知做法，本实现为朴素背包 DP，只能通过小数据点，
//       不作为满分做法承诺。
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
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
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M, K;
    cin >> N >> M >> K;
    vector<int> a(N);
    int maxA = 0;
    for (int &x : a) {
        cin >> x;
        maxA = max(maxA, x);
    }

    // 预处理阶乘与逆阶乘，用于计算组合数 C(n, x)。
    vector<ll> fact(maxA + 1), invfact(maxA + 1);
    fact[0] = 1;
    for (int i = 1; i <= maxA; ++i) fact[i] = fact[i - 1] * i % MOD;
    invfact[maxA] = qpow(fact[maxA], MOD - 2);
    for (int i = maxA; i >= 1; --i) invfact[i - 1] = invfact[i] * i % MOD;

    auto C = [&](int n, int x) -> ll {
        if (x < 0 || x > n) return 0;
        return fact[n] * invfact[x] % MOD * invfact[n - x] % MOD;
    };

    vector<ll> dp(M + 1, 0);
    dp[0] = 1;

    for (int ai : a) {
        vector<ll> ndp(M + 1, 0);
        int lim = min(K, ai);
        for (int j = 0; j <= M; ++j) {
            for (int x = 0; x <= min(lim, j); ++x) {
                ndp[j] = (ndp[j] + dp[j - x] * C(ai, x)) % MOD;
            }
        }
        dp.swap(ndp);
    }

    cout << dp[M] << '\n';
    return 0;
}
