// 蓝桥杯 2024 国赛 C/C++ B 组 · G · 数星星
// 题意：树上统计结点数在 [L,R] 区间内的“星星”子图个数（模 1e9+7）。
//       星星 = 一个中心点 + 若干直接相连的叶子；以 v 为中心、选 k 个邻居即得大小 k+1 的星星。
// 做法：预处理阶乘与逆元，按中心统计组合数 C(deg(v), k)。
//       大小 1 的星星为单个结点共 n 个；大小 2 的星星为每条边，全局只算一次 n-1 个，
//       不能在两个端点处重复累计；大小 ≥3 再按中心累加 C(deg(v), k)。
// 复杂度：O(n) 组合数查询；n≤1e5。
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll MOD = 1000000007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> deg(n + 1, 0);
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        ++deg[u];
        ++deg[v];
    }
    int L, R;
    cin >> L >> R;

    vector<ll> fac(n + 1), invFac(n + 1);
    fac[0] = 1;
    for (int i = 1; i <= n; ++i) fac[i] = fac[i - 1] * i % MOD;

    auto qpow = [](ll a, ll e) {
        ll r = 1;
        while (e) {
            if (e & 1) r = r * a % MOD;
            a = a * a % MOD;
            e >>= 1;
        }
        return r;
    };
    invFac[n] = qpow(fac[n], MOD - 2);
    for (int i = n - 1; i >= 0; --i) invFac[i] = invFac[i + 1] * (i + 1) % MOD;

    auto C = [&](int nn, int k) -> ll {
        if (k < 0 || k > nn) return 0;
        return fac[nn] * invFac[k] % MOD * invFac[nn - k] % MOD;
    };

    ll ans = 0;
    if (L <= 1 && 1 <= R) ans += n;          // 大小 1：单个结点
    if (L <= 2 && 2 <= R) ans += n - 1;      // 大小 2：每条边一次

    for (int v = 1; v <= n; ++v) {
        int lo = max(2, L - 1);
        int hi = min(R - 1, deg[v]);
        for (int k = lo; k <= hi; ++k) {
            ans = (ans + C(deg[v], k)) % MOD;
        }
    }

    cout << ans % MOD << "\n";
    return 0;
}
