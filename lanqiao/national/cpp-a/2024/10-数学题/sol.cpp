// 20146 数学题：Σ μ²(k)·⌊√(n/k)⌋·⌊√(m/k)⌋，整除分块 + 平方自由数计数 + 杜教筛
// 来源：题解区 Java AC（3547B，莫比乌斯 + Mertens + 超曲线分治）等价改写为 C++，并对常数做位图/紧凑化处理
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef unsigned long long ull;

static const int S = 3000000;

static int8_t mu[S + 1];
static int16_t prefixMu[S + 1];
static vector<bool> composite_(S + 1, false);
static int primes_[S / 10 + 100];
static int primeCount = 0;

static unordered_map<ll, ll> mertensCache;
static unordered_map<ll, ll> squareFreeCache;

static void sieve() {
    mu[1] = 1;
    prefixMu[0] = 0;
    for (int i = 2; i <= S; ++i) {
        if (!composite_[i]) {
            primes_[primeCount++] = i;
            mu[i] = -1;
        }
        for (int j = 0; j < primeCount; ++j) {
            ll v = 1LL * i * primes_[j];
            if (v > S) break;
            composite_[(int)v] = true;
            if (i % primes_[j] == 0) {
                mu[(int)v] = 0;
                break;
            }
            mu[(int)v] = (int8_t)(-mu[i]);
        }
    }
    for (int i = 1; i <= S; ++i) prefixMu[i] = (int16_t)(prefixMu[i - 1] + mu[i]);
}

static inline ll isqrt(ll x) {
    if (x <= 0) return 0;
    ll r = (ll)sqrt((double)x);
    while (r > 0 && r > x / r) --r;              // r*r > x
    while ((r + 1) <= x / (r + 1)) ++r;          // (r+1)^2 <= x
    return r;
}

static inline ll icbrt(ll x) {
    if (x <= 0) return 0;
    ll r = (ll)cbrt((double)x);
    while (r > 0 && r > x / r / r) --r;
    while ((r + 1) <= x / (r + 1) / (r + 1)) ++r;
    return r;
}

// 杜教筛：M(x) = Σ_{i≤x} μ(i)
static ll M(ll x) {
    if (x <= S) return prefixMu[(int)x];
    auto it = mertensCache.find(x);
    if (it != mertensCache.end()) return it->second;
    ll ans = 1;
    for (ll l = 2, r; l <= x; l = r + 1) {
        ll q = x / l;
        r = x / q;
        ans -= (r - l + 1) * M(q);
    }
    mertensCache.emplace(x, ans);
    return ans;
}

// Q(x)：不超过 x 的平方自由数个数（狄利克雷超曲线分治）
static ll Q(ll x) {
    if (x <= 0) return 0;
    auto it = squareFreeCache.find(x);
    if (it != squareFreeCache.end()) return it->second;
    ll t = icbrt(x);
    ll ans = -M(t) * t;
    for (ll i = 1; i <= t; ++i) {
        ans += (ll)mu[(int)i] * (x / (i * i));
        ans += M(isqrt(x / i));
    }
    squareFreeCache.emplace(x, ans);
    return ans;
}

int main() {
    ll n, m;
    if (scanf("%lld %lld", &n, &m) != 2) return 0;
    sieve();

    ull limit = (ull)min(n, m);
    ull ans = 0;
    for (ull l = 1, r; l <= limit; l = r + 1) {
        ll a = isqrt(n / (ll)l);
        ll b = isqrt(m / (ll)l);
        ull r1 = (ull)(n / (a * a));
        ull r2 = (ull)(m / (b * b));
        r = min(limit, min(r1, r2));
        ll cnt = Q((ll)r) - Q((ll)l - 1);
        ans += (ull)cnt * (ull)a * (ull)b;     // 平台按 unsigned long long 自然溢出
    }
    printf("%llu\n", ans);
    return 0;
}
