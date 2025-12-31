// 蓝桥杯 2020 省赛第二场 C/C++ A 组 E · 矩阵
//
// 题意：把 1..2020 填进 2×1010 的矩阵，行内右边比左边大、列内下边比上边大，求方案数 mod 2020。
// 做法：这是标准杨表 (1010,1010) 的个数，即 Cat(1010) = C(2020,1010)/1011（等价于 C(2020,1010)-C(2020,1009)）。
//       mod 2020 非素数，不能直接求逆元：把素因子 2、5、101 从分子/分母里抽出来单独记指数，
//       剩下的因子与 2020 互素可正常求逆元，最后乘回 2^a·5^b·101^c。
// 复杂度：O(1010 log 2020)，答案 1340。
#include <bits/stdc++.h>
#include <cassert>
using namespace std;
typedef long long ll;

static const ll MOD = 2020;
static const int PR[] = {2, 5, 101};  // 2020 = 2^2 * 5 * 101

ll exgcd(ll a, ll b, ll &x, ll &y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }
    ll g = exgcd(b, a % b, y, x);
    y -= a / b * x;
    return g;
}
ll inv(ll a, ll m) {
    ll x, y;
    exgcd(a, m, x, y);
    return ((x % m) + m) % m;
}
ll pw(ll b, ll e) {
    ll r = 1 % MOD;
    b %= MOD;
    while (e) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

// C(n, k) mod 2020，指数记账处理 2 / 5 / 101
ll binomMod(int n, int k) {
    ll res = 1, e[3] = {0, 0, 0};
    for (int i = 1; i <= k; ++i) {
        ll a = n - k + i, b = i;
        for (int t = 0; t < 3; ++t) {
            while (a % PR[t] == 0) { a /= PR[t]; ++e[t]; }
            while (b % PR[t] == 0) { b /= PR[t]; --e[t]; }
        }
        res = res * (a % MOD) % MOD * inv(b % MOD, MOD) % MOD;
    }
    for (int t = 0; t < 3; ++t) res = res * pw(PR[t], e[t]) % MOD;
    return res;
}

int main() {
    int n = 1010;
    // 主算法：Cat(1010) = C(2020,1010) / 1011
    ll a = binomMod(2 * n, n) * inv(1011 % MOD, MOD) % MOD;
    // 另一种写法：Cat(n) = C(2n,n) - C(2n,n-1)
    ll b = ((binomMod(2 * n, n) - binomMod(2 * n, n - 1)) % MOD + MOD) % MOD;
    assert(a == b);  // 两种写法必须一致
    cout << a << '\n';
    return 0;
}
