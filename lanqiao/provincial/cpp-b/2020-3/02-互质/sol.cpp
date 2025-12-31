// 蓝桥杯 2020 省赛 第三场 C/C++ B 组 · B · 互质
// 组别：C/C++ A 组 · C/C++ B 组（洛谷 P8721 填空问题 B）
//
// 题意：求 [1, 2023^2023] 中与 2023 互质的整数个数，对 1e9+7 取模。
// 做法：2023 = 7 * 17^2，质因子只有 7 和 17，故
//       「与 2023 互质」<=> 「既不被 7 整除也不被 17 整除」。
//       在一个完整周期 2023 内恰有 2023*(6/7)*(16/17) = 1632 个，
//       2023^2023 是 2023 的整数倍，所以答案 = 2023^2023 * 96 / 119（除以 119 用逆元）。
// 复杂度：O(log 2023)。答案 459368369。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 1000000007LL;

static ll pw(ll b, ll e) {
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
    const ll N = 2023;
    // 校验：质因子分解 2023 = 7 * 17 * 17
    ll x = N, phi = N;
    for (ll p = 2; p * p <= x; ++p) {
        if (x % p == 0) {
            phi = phi / p * (p - 1);
            while (x % p == 0) x /= p;
        }
    }
    if (x > 1) phi = phi / x * (x - 1);   // phi(2023) = 1632

    // 周期内互质个数 = phi(2023)，答案 = 2023^2023 / 2023 * phi = 2023^2022 * phi
    ll ans = pw(N, N) % MOD * (phi % MOD) % MOD * pw(N, MOD - 2) % MOD;
    // 等价写法：ans = pw(N, N - 1) * phi % MOD
    fprintf(stderr, "phi(2023) = %lld\n", phi);
    fprintf(stderr, "check  pw(2023,2022)*1632 = %lld\n", pw(N, N - 1) % MOD * (phi % MOD) % MOD);
    printf("%lld\n", ans);
    return 0;
}
