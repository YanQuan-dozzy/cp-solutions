// 蓝桥杯 2024 国赛 C/C++ A 组 · F · gcd与lcm
// 题意：求长度为 n、最大公约数为 x、最小公倍数为 y 的序列个数，答案对 998244353 取模。
// 做法：若 x 不整除 y 则无解。令 z = y/x，对 z 的每个素因子 p^e 独立计数：
// 序列每个元素在该素因子上的指数 ∈ [0,e]，要求最小值为 0 且最大值为 e。
// 容斥：(e+1)^n − 2·e^n + (e−1)^n（去掉全缺 0、全缺 e，加回两者都缺）。
// 各素因子方案数相乘。复杂度 O(T·√z)，快速幂 O(log n)。
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 998244353;

long long qpow(long long a, long long e) {
    long long r = 1;
    a %= MOD;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        long long x, y, n;
        cin >> x >> y >> n;

        if (y % x != 0) {          // gcd 不可能大于 lcm，无解
            cout << 0 << '\n';
            continue;
        }

        long long z = y / x;
        long long ans = 1;

        for (long long p = 2; p * p <= z; ++p) {
            if (z % p == 0) {
                int e = 0;
                while (z % p == 0) { z /= p; ++e; }
                long long ways = (qpow(e + 1, n) - 2 * qpow(e, n) + qpow(e - 1, n)) % MOD;
                ways = (ways % MOD + MOD) % MOD;
                ans = ans * ways % MOD;
            }
        }
        if (z > 1) {               // 剩余一个指数为 1 的素因子
            long long ways = (qpow(2, n) - 2 + MOD) % MOD;
            ans = ans * ways % MOD;
        }

        cout << ans << '\n';
    }
    return 0;
}
