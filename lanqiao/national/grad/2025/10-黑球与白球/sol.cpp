// 蓝桥杯 2025 国赛 研究生组 · J · 黑球与白球（洛谷 P15443）
// 题意：n 白 m 黑，每轮随机取 5 球并全染成多数色，求 k 轮后同色的概率，mod 998244353。
// 做法：DP 状态为当前白球数 w。一轮取到 r 个白球的超几何概率
//       C(w,r)C(N-w,5-r)/C(N,5)；r>=3 染白（w+=5-r），否则染黑（w-=r）。
//       最后同色概率 = dp[0]+dp[N]。组合数与逆元预处理，模 998244353。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 998244353;

ll modpow(ll a, ll e) { ll r = 1; while (e) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; } return r; }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;
    int N = n + m;

    vector<ll> fac(N + 1), ifac(N + 1);
    fac[0] = 1;
    for (int i = 1; i <= N; ++i) fac[i] = fac[i - 1] * i % MOD;
    ifac[N] = modpow(fac[N], MOD - 2);
    for (int i = N; i >= 1; --i) ifac[i - 1] = ifac[i] * i % MOD;
    auto C = [&](int a, int b) -> ll {
        if (b < 0 || b > a) return 0;
        return fac[a] * ifac[b] % MOD * ifac[a - b] % MOD;
    };

    ll denom = C(N, 5);
    ll invDenom = modpow(denom, MOD - 2);

    vector<ll> dp(N + 1, 0), nxt(N + 1, 0);
    dp[n] = 1;

    for (int round = 0; round < k; ++round) {
        fill(nxt.begin(), nxt.end(), 0);
        for (int w = 0; w <= N; ++w) {
            if (dp[w] == 0) continue;
            for (int r = 0; r <= 5; ++r) {
                ll p = C(w, r) * C(N - w, 5 - r) % MOD * invDenom % MOD;
                if (p == 0) continue;
                int nw = (r >= 3) ? w + (5 - r) : w - r;
                nxt[nw] = (nxt[nw] + dp[w] * p) % MOD;
            }
        }
        dp.swap(nxt);
    }

    ll ans = (dp[0] + dp[N]) % MOD;
    cout << ans << "\n";
    return 0;
}
