// 蓝桥 20138 全 X 数（2024 国赛 Python B 组 G）
// 全 X 数 = d·R_k，R_k=(10^k-1)/9。n | d·R_k  <=>  (9·n/g) | (10^k-1)，即 k = ord_{9mp}(10)，mp=n/gcd(n,d)。
// 用「因子分解 + 逐步除阶」求乘法阶，避免线性递推 1e9 步。
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
typedef __int128 i128;
static const long long MOD = 998244353;

static u64 mulmod(u64 a, u64 b, u64 m) { return (u64)((i128)a * b % m); }
static u64 powmod(u64 a, u64 e, u64 m) {
    u64 r = 1 % m; a %= m;
    while (e) { if (e & 1) r = mulmod(r, a, m); a = mulmod(a, a, m); e >>= 1; }
    return r;
}
static u64 gcd_u(u64 a, u64 b) { while (b) { u64 t = a % b; a = b; b = t; } return a; }
static vector<u64> factor(u64 x) {
    vector<u64> ps;
    for (u64 p = 2; p * p <= x; ++p) {
        if (x % p == 0) { ps.push_back(p); while (x % p == 0) x /= p; }
    }
    if (x > 1) ps.push_back(x);
    return ps;
}

int main() {
    u64 n;
    if (!(cin >> n)) return 0;
    long long bestK = -1; int bestD = 0;
    for (int d = 1; d <= 9; ++d) {
        u64 mp = n / gcd_u(n, (u64)d);          // n | d·R_k  <=>  mp | R_k
        if (mp % 2 == 0 || mp % 5 == 0) continue; // R_k 与 10 互素，mp 含 2/5 时无解
        u64 mod = 9 * mp;                         // mp | R_k  <=>  9mp | 10^k-1
        if (powmod(10, 1, mod) == 1) { /* 保持通用性，不特判 */ }
        // ord = ord_mod(10)：先取 phi，再按 phi 的素因子逐个除
        u64 phi = mod, t = mod;
        for (u64 p : factor(t)) phi = phi / p * (p - 1);
        u64 ord = phi;
        for (u64 p : factor(phi)) while (ord % p == 0 && powmod(10, ord / p, mod) == 1) ord /= p;
        if (powmod(10, ord, mod) != 1) continue;
        if (bestK < 0 || (long long)ord < bestK || ((long long)ord == bestK && d < bestD)) { bestK = (long long)ord; bestD = d; }
    }
    if (bestK < 0) { cout << -1 << "\n"; return 0; }
    u64 p10 = powmod(10, (u64)bestK, (u64)MOD);
    u64 inv9 = powmod(9, (u64)MOD - 2, (u64)MOD);
    u64 rep = (u64)((i128)((p10 + MOD - 1) % MOD) * inv9 % MOD);
    cout << (long long)((i128)bestD * rep % MOD) << "\n";
    return 0;
}
