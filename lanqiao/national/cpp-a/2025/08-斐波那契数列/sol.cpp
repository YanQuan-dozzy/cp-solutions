// 蓝桥杯 2025 国赛 C/C++ A 组 · H · 斐波那契数列
// G1=2, G2=3, Gi=G(i-1)*G(i-2)。把 Gi 写成 2^{a_i}·3^{b_i}，则 a、b 都是斐波那契型递推。
// 前缀和化简：∑a_i=F_n，∑b_i=F_{n+1}-1（F 为标准斐波那契 F1=F2=1）。
// 答案 P_n = 2^{F_n} · 3^{F_{n+1}-1} mod 998244353。
// n ≤ 1e18，用快速倍增求斐波那契；指数按费马小定理对 M-1 取模。复杂度 O(log n)。
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 998244353;
const long long PHI = MOD - 1; // 指数模数（M 为质数）

// 快速倍增：返回 (F_k, F_{k+1})，模 modu
pair<long long, long long> fib(long long k, long long modu) {
    if (k == 0) return {0, 1};
    auto [a, b] = fib(k >> 1, modu); // a=F_t, b=F_{t+1}, t=k/2
    long long c = a * ((2 * b - a + modu) % modu) % modu; // F_{2t}
    long long d = (a * a % modu + b * b % modu) % modu;    // F_{2t+1}
    if (k & 1) return {d, (c + d) % modu};
    return {c, d};
}

long long qpow(long long base, long long e, long long modu) {
    long long res = 1 % modu;
    base %= modu;
    while (e > 0) {
        if (e & 1) res = res * base % modu;
        base = base * base % modu;
        e >>= 1;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long n;
    cin >> n;
    auto [fn, fn1] = fib(n, PHI);
    long long e2 = fn;
    long long e3 = ((fn1 - 1) % PHI + PHI) % PHI;
    long long ans = qpow(2, e2, MOD) * qpow(3, e3, MOD) % MOD;
    cout << ans << '\n';
    return 0;
}
