// 蓝桥杯 2026 省赛 C/C++ B 组 · B · 双碳战略
//
// 题意：2026 盏灯初始全亮。第奇数次指令选 i 翻转后缀 [i, n]，第偶数次指令选 i 翻转前缀 [1, i]，
//       指令必须从奇数次开始交替执行。求 2^n 个终态各自「最少指令数」之和（n = 2026），对 998244353 取模。
// 做法：令 d[1] = x[1]，d[i] = x[i] xor x[i-1]，则后缀翻转 i 只改 d[i]，前缀翻转 i 只改 d[1] 与 d[i+1]
//       （i = n 时只改 d[1]）。设 k = d[2..n] 中 1 的个数，c = d[1]：
//         t 次操作的最少代价只与 (c, k) 有关，可达上界 A(t, c) = t - ((c + floor(t/2)) mod 2)，
//         即 A(t,0) = t (t 模 4 为 0/1) 或 t-1 (t 模 4 为 2/3)，A(t,1) 正好相反。
//         于是 f(0,k) + f(1,k) = 2k + 1，总和 = sum_k C(n-1,k)(2k+1) = n * 2^(n-1)。
// 复杂度：O(1)（快速幂），答案即 n * 2^(n-1) mod 998244353。
// 答案：792264670
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 998244353;

ll pw(ll b, ll e) {
    ll r = 1;
    b %= MOD;
    while (e) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    const ll n = 2026;
    // 答案 = n * 2^(n-1) mod 998244353
    printf("%lld\n", n % MOD * pw(2, n - 1) % MOD);  // 792264670
    return 0;
}
