// 蓝桥杯 2022 省赛 C/C++ B 组 · G · 积木画
//
// 题意：用 I 型（2 格，可横可竖）和 L 型（3 格，可旋转）积木铺满 2 x N 的画布，求方案数（模 1e9+7）。
// 做法：按列 DP，f[1]=1, f[2]=2, f[3]=5，之后 f[n] = 2*f[n-1] + f[n-3]。
//   推导：2 x n 的最后两列要么全是竖直 I / 两条横 I / 两个 L 组成 2x2（贡献 2*f[n-1] 的一部分），
//   要么由一个 L 与前面的缺口衔接（新增 f[n-3]），整理即得上式（已用暴力枚举 n<=10 核对）。
// 复杂度：O(N) 时间、O(1) 空间。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 1000000007LL;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    if (n == 1) { puts("1"); return 0; }
    if (n == 2) { puts("2"); return 0; }
    if (n == 3) { puts("5"); return 0; }
    ll f1 = 1, f2 = 2, f3 = 5;  // f(1), f(2), f(3)
    for (int i = 4; i <= n; ++i) {
        ll f4 = (2 * f3 + f1) % MOD;
        f1 = f2;
        f2 = f3;
        f3 = f4;
    }
    printf("%lld\n", f3);
    return 0;
}
