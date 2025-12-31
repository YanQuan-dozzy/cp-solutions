// 蓝桥杯 2020 国赛 C/C++ A 组 · H · 蓝跳跳
// 做法：F_i 末步为小跳(<p)的方案数，G_i 末步为大跳(>=p)的方案数；
//       F_i=Σ_{j<p}(F_{i-j}+G_{i-j})，G_i=Σ_{j=p..k}F_{i-j}。
//       消去 G 得到 F 的线性递推，阶数 r=k+p-1，用 Kitamasa 多项式快速幂求第 L 项
// 复杂度：O(r^2 log L)，r≤1999
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 20201114;

int k, p, r;
ll L;
vector<ll> coef;   // coef[t], t=1..r
vector<ll> initF;

vector<ll> mul(const vector<ll>& a, const vector<ll>& b) {
    vector<ll> c(2 * r, 0);
    for (int i = 0; i < r; ++i) if (a[i])
        for (int j = 0; j < r; ++j) if (b[j])
            c[i + j] = (c[i + j] + a[i] * b[j]) % MOD;
    for (int deg = 2 * r - 1; deg >= r; --deg) {
        if (!c[deg]) continue;
        for (int t = 1; t <= r; ++t)
            c[deg - t] = (c[deg - t] + c[deg] * coef[t]) % MOD;
    }
    c.resize(r);
    return c;
}

ll kitamasa(ll N) {
    if (N < r) return initF[N];
    vector<ll> res(r, 0), base(r, 0);
    res[0] = 1; base[1] = 1;
    while (N > 0) {
        if (N & 1) res = mul(res, base);
        base = mul(base, base);
        N >>= 1;
    }
    ll ans = 0;
    for (int i = 0; i < r; ++i) ans = (ans + res[i] * initF[i]) % MOD;
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin >> k >> p >> L;

    int R = 2 * k + 5;
    vector<ll> F(R, 0), G(R, 0);
    F[0] = 1;
    for (int i = 1; i < R; ++i) {
        for (int j = 1; j <= p - 1; ++j) if (i - j >= 0)
            F[i] = (F[i] + F[i - j] + G[i - j]) % MOD;
        for (int j = p; j <= k; ++j) if (i - j >= 0)
            G[i] = (G[i] + F[i - j]) % MOD;
    }

    r = max(1, k + p - 1);
    coef.assign(r + 1, 0);
    for (int t = 1; t <= p - 1; ++t) coef[t] = 1;
    for (int j = 1; j <= p - 1; ++j)
        for (int h = p; h <= k; ++h)
            coef[j + h] = (coef[j + h] + 1) % MOD;
    initF.assign(r, 0);
    for (int i = 0; i < r; ++i) initF[i] = F[i];

    ll FL = kitamasa(L);
    ll GL = 0;
    for (int h = p; h <= k; ++h) if (L - h >= 0)
        GL = (GL + kitamasa(L - h)) % MOD;
    cout << (FL + GL) % MOD << "\n";
    return 0;
}
