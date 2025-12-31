// 蓝桥杯 2024 国赛 C/C++ A 组 · J · 数学题
// 题意：统计 1≤i≤n, 1≤j≤m 中 ij 为完全平方数的有序对数（答案不超 unsigned long long）。
// 推导：把每个数写成 平方因子 × 平方自由核。ij 为平方 ⇔ i、j 的平方自由核相同。
// 按平方自由核 k 计数：核为 k 的 i 有 ⌊√(n/k)⌋ 个，j 有 ⌊√(m/k)⌋ 个，故
//   答案 = ∑_{k=1}^{min(n,m)} μ²(k)·⌊√(n/k)⌋·⌊√(m/k)⌋。
// 整除分块把 k 分成若干 x=⌊√(n/k)⌋、y=⌊√(m/k)⌋ 都不变的区间；
// 区间内平方自由数个数 = Sf(r)−Sf(l−1)。Sf(x)=∑_{d≤√x} μ(d)⌊x/d²⌋，
// μ 前缀用杜教筛，小阈值内线性筛预处理。
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using ull = unsigned long long;

const int B = 1000000;
int mu[B + 1];
int prefMu[B + 1];
int prefSf[B + 1];
bool comp[B + 1];
vector<int> pr;
unordered_map<ll, int> mpMu;
unordered_map<ll, ll> mpSf;

ll isqrt(ll x) {
    ll r = (ll)sqrtl((long double)x);
    while ((r + 1) * (r + 1) <= x) ++r;
    while (r * r > x) --r;
    return r;
}

void sieve() {
    mu[1] = 1;
    for (int i = 2; i <= B; ++i) {
        if (!comp[i]) { pr.push_back(i); mu[i] = -1; }
        for (int p : pr) {
            ll k = 1LL * i * p;
            if (k > B) break;
            comp[k] = true;
            if (i % p == 0) { mu[k] = 0; break; }
            mu[k] = -mu[i];
        }
    }
    for (int i = 1; i <= B; ++i) {
        prefMu[i] = prefMu[i - 1] + mu[i];
        prefSf[i] = prefSf[i - 1] + (mu[i] != 0);
    }
}

// 杜教筛：μ 的前缀和 S(x)=1−∑_{l=2}^x S(⌊x/l⌋)·(r−l+1)
int djsMu(ll x) {
    if (x <= B) return prefMu[x];
    auto it = mpMu.find(x);
    if (it != mpMu.end()) return it->second;
    ll ans = 1;
    for (ll l = 2, r; l <= x; l = r + 1) {
        r = x / (x / l);
        ans -= (r - l + 1) * djsMu(x / l);
    }
    mpMu[x] = (int)ans;
    return (int)ans;
}

// 不超过 x 的平方自由数个数：∑_{d≤√x} μ(d)⌊x/d²⌋，按 v=⌊x/d²⌋ 分块
ll squarefree(ll x) {
    if (x <= B) return prefSf[x];
    auto it = mpSf.find(x);
    if (it != mpSf.end()) return it->second;
    ll res = 0;
    for (ll l = 1, r, v; l * l <= x; l = r + 1) {
        v = x / (l * l);
        r = isqrt(x / v);
        res += v * (djsMu(r) - djsMu(l - 1));
    }
    mpSf[x] = res;
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    sieve();

    ll n, m;
    cin >> n >> m;
    ll lim = min(n, m);
    ull ans = 0;

    for (ll l = 1, r, x, y; l <= lim; l = r + 1) {
        x = isqrt(n / l);
        y = isqrt(m / l);
        r = min(n / (x * x), m / (y * y));
        ans += (ull)(squarefree(r) - squarefree(l - 1)) * x * y;
    }
    cout << ans << '\n';
    return 0;
}
