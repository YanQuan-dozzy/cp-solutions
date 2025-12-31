// 蓝桥杯 2026 省赛 C/C++ C 组 · B · 量子 2048
//
// 题意：2048×2048 的 0/1 矩阵，要求每行、每列 1 的个数为奇数，任意 2×2 子块 1 的个数为奇数，
//       求方案数模 998244353。（与 2026 省 A 组 B 题同题）
// 做法：2×2 约束的通解为 A[i][j] = x_i ⊕ y_j ⊕ ((i-1)(j-1) mod 2)；
//       n = 2048 时行、列奇偶各退化为「全体 x 异或 = 1」「全体 y 异或 = 1」，
//       再除去 (x,y) 全体取反造成的 2 倍重复，方案数 = 2^(2n-3) = 2^4093。
// 复杂度：O(log n)
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 998244353;

static ll qpow(ll b, ll e) {
    ll r = 1 % MOD;
    while (e) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    int n = 2048;
    printf("%lld\n", qpow(2, 2LL * n - 3));   // 618395416
    return 0;
}
