// 蓝桥杯 2023 国赛 C/C++ A 组 · B · 2023 次方
// 求 2^(3^(4^(...^2023))) mod 2023。用扩展欧拉定理递归降幂：
// tower(i,m) = i ^ tower(i+1, φ(m)) mod m；当底数与模数不互质时，
// 指数取 e + φ(m)（扩展欧拉定理对充分大的指数成立）。
// 模数很快降到 1，递归深度很小。答案 869（CRT：mod 7 = 1、mod 289 = 2 独立互证）。
#include <bits/stdc++.h>
using namespace std;

const int TOP = 2023;

long long euler_phi(long long x) {
    long long res = x, t = x;
    for (long long p = 2; p * p <= t; ++p) {
        if (t % p == 0) {
            while (t % p == 0) t /= p;
            res = res / p * (p - 1);
        }
    }
    if (t > 1) res = res / t * (t - 1);
    return res;
}

long long pow_mod(long long a, long long e, long long mod) {
    if (mod == 1) return 0;
    long long r = 1 % mod;
    a %= mod;
    while (e > 0) {
        if (e & 1) r = r * a % mod;
        a = a * a % mod;
        e >>= 1;
    }
    return r;
}

// i^(i+1)^(...^TOP) mod m
long long tower(int i, long long m) {
    if (m == 1) return 0;
    if (i == TOP) return TOP % m;
    long long ph = euler_phi(m);
    long long e = tower(i + 1, ph);
    return pow_mod(i, e + ph, m);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << tower(2, 2023) << "\n";
    return 0;
}
