// 蓝桥杯 2023 省赛 C/C++ C 组 · G · 互质数的个数
//
// 题意：求 [1, a^b) 中与 a^b 互质的数的个数，模 998244353。
// 做法：答案就是 φ(a^b)。设 a = ∏ p_i^{e_i}，则
//         φ(a^b) = ∏ p_i^{e_i b - 1} (p_i - 1)。
//       指数 e_i·b-1 可到 3e19，对 p_i ≠ MOD 用费马小定理把指数对 MOD-1 取模；
//       若 p_i == MOD（MOD 是 998244353，a 可达 1e9），该项在指数 ≥1 时恒为 0，
//       只有 b = e_i = 1（指数为 0）时取 p_i - 1 ≡ MOD-1。
// 复杂度：O(sqrt(a) + log)
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef __int128 lll;
const ll MOD = 998244353;

static ll qpow(ll b, ll e) {
    ll r = 1 % MOD;
    b %= MOD;
    while (e > 0) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    ll a, b;
    if (scanf("%lld %lld", &a, &b) != 2) return 0;

    ll ans = 1;
    ll x = a;
    for (ll p = 2; p * p <= x; ++p) {
        if (x % p) continue;
        int e = 0;
        while (x % p == 0) { x /= p; ++e; }
        lll expo = (lll)e * b - 1;                       // e*b-1
        ll term;
        if (p == MOD) {
            term = (expo == 0) ? (MOD - 1) : 0;          // 指数 ≥1 时该因子含 MOD
        } else {
            ll ex = (ll)(expo % (MOD - 1));              // 费马小定理
            term = qpow(p % MOD, ex) * ((p - 1) % MOD) % MOD;
        }
        ans = ans * term % MOD;
    }
    if (x > 1) {                                         // 剩下一个质因子，指数为 1
        lll expo = (lll)b - 1;
        ll term;
        if (x == MOD) term = (expo == 0) ? (MOD - 1) : 0;
        else term = qpow(x % MOD, (ll)(expo % (MOD - 1))) * ((x - 1) % MOD) % MOD;
        ans = ans * term % MOD;
    }
    printf("%lld\n", ans);
    return 0;
}
