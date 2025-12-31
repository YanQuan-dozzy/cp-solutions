#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 1000000007LL;
const ll PHI = MOD - 1;          // 费马小定理，指数对 MOD-1 取模

static ll pw(ll b, ll e) {
    b %= MOD;
    ll r = 1;
    while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; }
    return r;
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<ll> pre(n + 1, 0);
    for (int i = 0; i < n; ++i) { ll x; scanf("%lld", &x); pre[i + 1] = pre[i] + x; }

    // 段 [i..j] 在所有切法里出现的次数（对 MOD-1 取模），用组合数表
    int MX = n + 2;
    vector<vector<int>> C(MX + 1, vector<int>(MX + 1, 0));
    for (int i = 0; i <= MX; ++i) {
        C[i][0] = 1;
        for (int j = 1; j <= i; ++j)
            C[i][j] = (int)(((ll)C[i - 1][j - 1] + C[i - 1][j]) % PHI);
    }
    auto binom = [&](int a, int b) -> ll {
        if (b < 0 || a < 0 || b > a) return 0;
        return C[a][b];
    };

    ll ans = 1;
    for (int i = 0; i < n; ++i)
        for (int j = i; j < n; ++j) {
            ll e;
            if (i == 0 && j == n - 1) e = (m == 1) ? 1 : 0;
            else if (i == 0)          e = binom(n - 2 - j, m - 2);
            else if (j == n - 1)      e = binom(i - 1, m - 2);
            else                      e = binom(i + n - j - 3, m - 3);

            if (e == 0) continue;
            ll s = (pre[j + 1] - pre[i]) % MOD;
            if (s < 0) s += MOD;
            if (s == 0) { printf("0\n"); return 0; }   // 段和为 MOD 的倍数，整体必然为 0
            ans = ans * pw(s, e) % MOD;
        }
    printf("%lld\n", ans);
    return 0;
}
