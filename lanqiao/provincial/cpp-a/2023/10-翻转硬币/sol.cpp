// 蓝桥杯 2023 省赛 C/C++ A 组 · J · 翻转硬币
// 题意：n 枚硬币，第 1 枚朝下、其余朝上；一次操作选整数 i，翻转所有下标为 i 倍数的硬币，
//       求让全部硬币朝上的最少操作次数。
// 结论：设 x_i ∈{0,1} 表示是否使用操作 i，则第 j 枚硬币被翻 sum_{i|j} x_i 次。
//       要求 j=1 翻奇数次、j>=2 翻偶数次，即 (x * 1)(j) = eps(j)，由 Möbius 反演得 x = μ。
//       故最少操作次数 = [1,n] 中 μ 非零的个数 = 无平方因子数个数 = Σ_{d<=√n} μ(d)·⌊n/d²⌋。
// 做法：把 d 按 ⌊n/d²⌋ 的取值分块（块数 O(n^{1/3})），需要莫比乌斯函数前缀和 M(x)：
//       x <= lim 查线性筛表，x > lim 用杜教筛 M(x) = 1 - Σ_{l=2}^{x} (r-l+1)·M(⌊x/l⌋)（整除分块 + 记忆化）。
//       取 lim ≈ n^{2/5}，总复杂度约 O(n^{2/5} + √n·log n)。
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

static int lim;
static vector<signed char> mu;   // 莫比乌斯函数
static vector<int> mert;         // 前缀和 M(x)
static vector<int> primes;
static vector<bool> comp;
static unordered_map<ll, int> memo;

static ll isqrt(ll x) {
    if (x <= 0) return 0;
    ll r = (ll)sqrtl((long double)x);
    while (r > 0 && r > x / r) --r;
    while (r + 1 <= x / (r + 1)) ++r;
    return r;
}

static void sieve() {
    mu.assign(lim + 1, 0);
    mert.assign(lim + 1, 0);
    comp.assign(lim + 1, false);
    if (lim >= 1) mu[1] = 1;
    for (int i = 2; i <= lim; ++i) {
        if (!comp[i]) { primes.push_back(i); mu[i] = -1; }
        for (int p : primes) {
            ll v = (ll)i * p;
            if (v > lim) break;
            comp[v] = true;
            if (i % p == 0) { mu[v] = 0; break; }
            mu[v] = (signed char)(-mu[i]);
        }
    }
    for (int i = 1; i <= lim; ++i) mert[i] = mert[i - 1] + mu[i];
}

// 莫比乌斯函数前缀和：小范围查表，大范围杜教筛
static int Mertens(ll x) {
    if (x <= lim) return mert[x];
    auto it = memo.find(x);
    if (it != memo.end()) return it->second;
    ll res = 1;
    for (ll l = 2, r; l <= x; l = r + 1) {
        r = x / (x / l);                       // 整除分块
        res -= (r - l + 1) * Mertens(x / l);
    }
    memo[x] = (int)res;
    return (int)res;
}

int main() {
    ll n;
    if (scanf("%lld", &n) != 1) return 0;
    lim = (int)powl((long double)n, 0.4) + 10;  // ≈ n^{2/5}
    if (lim < 1000) lim = 1000;
    if (lim > 16000000) lim = 16000000;
    sieve();

    ll m = isqrt(n), ans = 0;
    for (ll l = 1, r; l <= m; l = r + 1) {
        ll q = n / (l * l);      // 本块内 ⌊n/d²⌋ 恒为 q
        r = isqrt(n / q);        // 满足 d² <= n/q 的最大 d
        if (r < l) r = l;
        if (r > m) r = m;
        ans += (ll)(Mertens(r) - Mertens(l - 1)) * q;
    }
    printf("%lld\n", ans);
    return 0;
}
