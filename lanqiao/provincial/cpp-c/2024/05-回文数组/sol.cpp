// 蓝桥杯 2024 省赛 C/C++ C 组 · E · 回文数组
//
// 题意：每次可把 1 个数加/减 1，或把相邻两个数同时加/减 1，求变成回文数组的最少操作次数。
// 做法：只关心对称位置的差 d_i = a_i - a_{n+1-i}（i = 1..n/2），目标是让所有 d_i 变成 0。
//       一次操作等价于：给某个 d_i 加减 1，或给相邻两个 d_i 同向加减 1。
//       相邻两个 d 同向调整可以「配对」省操作，且只对同号的相邻 d 有意义（异号配对等于白做）。
//       因此把 d 按符号切成若干段，每段内贪心配对：
//         carry 表示上一个元素可提供给右边的量，能用则用，段内操作数 = Σ|d| - 配对量。
// 复杂度：O(n)
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<ll> a(n + 1);
    for (int i = 1; i <= n; ++i) scanf("%lld", &a[i]);

    int m = n / 2;
    vector<ll> d(m + 1);
    for (int i = 1; i <= m; ++i) d[i] = a[i] - a[n + 1 - i];

    ll ans = 0;
    int i = 1;
    while (i <= m) {
        if (d[i] == 0) { ++i; continue; }
        bool pos = d[i] > 0;
        ll total = 0, carry = 0, matched = 0;
        int j = i;
        while (j <= m && d[j] != 0 && (d[j] > 0) == pos) {
            ll x = llabs(d[j]);
            total += x;
            ll take = min(carry, x);
            matched += take;
            carry = x - take;
            ++j;
        }
        ans += total - matched;
        i = j;
    }
    printf("%lld\n", ans);
    return 0;
}
