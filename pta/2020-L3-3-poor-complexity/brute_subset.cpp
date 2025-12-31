// 原始版本：按子集枚举容斥。O(2^t) / 子串，x 全同时 t 可达 n-1，必 TLE。仅作正确性基线。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 998244353;
ll pw(ll b, ll e) {
    b %= MOD; ll r = 1;
    while (e > 0) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; }
    return r;
}
struct DSU {
    vector<int> p, rk;
    DSU(int n) : p(n), rk(n, 0) { for (int i = 0; i < n; i++) p[i] = i; }
    int find(int x) { while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; } return x; }
    bool uni(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (rk[a] < rk[b]) swap(a, b);
        p[b] = a; if (rk[a] == rk[b]) rk[a]++;
        return true;
    }
};
int main() {
    int T; scanf("%d", &T);
    while (T--) {
        int n; ll m; scanf("%d %lld", &n, &m);
        vector<ll> x(n);
        for (int i = 0; i < n; i++) scanf("%lld", &x[i]);
        vector<ll> pwM(n + 2);
        pwM[0] = 1;
        for (int i = 1; i <= n + 1; i++) pwM[i] = pwM[i - 1] * (m % MOD) % MOD;
        ll ans = 0;
        for (int a = 0; a < n; a++) {
            for (int b = a; b < n; b++) {
                int L = b - a + 1;
                vector<int> E;                     // 更早同 x 模式的 shift
                for (int ap = 0; ap < a; ap++) {
                    bool ok = true;
                    for (int k = 0; k < L; k++)
                        if (x[ap + k] != x[a + k]) { ok = false; break; }
                    if (ok) E.push_back(a - ap);
                }
                int k = (int)E.size();
                ll G = 0;
                for (int mask = 0; mask < (1 << k); mask++) {
                    DSU dsu(b + 1);
                    int unions = 0;
                    for (int j = 0; j < k; j++) if (mask >> j & 1) {
                        int d = E[j];
                        for (int t = 0; t < L; t++)
                            if (dsu.uni(a - d + t, a + t)) unions++;
                    }
                    int c = (b + 1) - unions;
                    ll term = pwM[c];
                    if (__builtin_popcount((unsigned)mask) & 1) term = (MOD - term) % MOD;
                    G = (G + term) % MOD;
                }
                ans = (ans + pwM[n - 1 - b] * G) % MOD;
            }
        }
        printf("%lld\n", ans % MOD);
    }
    return 0;
}
