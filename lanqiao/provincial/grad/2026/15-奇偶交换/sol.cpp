// 蓝桥杯 2026 省赛 研究生组 · O · 奇偶交换
//
// 题意：序列元素为 0..3，可交换相邻两数当且仅当二者之和为奇数（即一奇一偶）。求能得到的
//       不同序列数 mod 998244353。
// 做法：相邻交换只发生在「一个奇数、一个偶数」之间，所以奇数之间、偶数之间的相对顺序永远不变
//       （它们从不相邻交换）。于是目标序列由「奇数子序列」与「偶数子序列」的任意交错决定；
//       而奇数只取值 1/3、偶数只取值 0/2，两者取值集合不相交，任何交错都对应不同序列。
//       答案 = C(N, 奇数个数)。
// 复杂度：O(N)
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 998244353;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    int odd = 0;
    for (int i = 0; i < n; ++i) {
        int x;
        scanf("%d", &x);
        if (x & 1) ++odd;
    }
    vector<ll> fac(n + 1), ifac(n + 1);
    fac[0] = 1;
    for (int i = 1; i <= n; ++i) fac[i] = fac[i - 1] * i % MOD;
    auto qpow = [&](ll b, ll e) {
        ll r = 1;
        b %= MOD;
        while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; }
        return r;
    };
    ifac[n] = qpow(fac[n], MOD - 2);
    for (int i = n; i > 0; --i) ifac[i - 1] = ifac[i] * i % MOD;
    ll ans = fac[n] * ifac[odd] % MOD * ifac[n - odd] % MOD;
    printf("%lld\n", ans);
    return 0;
}
