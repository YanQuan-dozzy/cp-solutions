// 蓝桥杯 2026 省赛 研究生组 · B · 量子 2048
//
// 题意：2048×2048 的 0/1 矩阵，每行、每列 1 的个数为奇数，任意 2×2 子块 1 的个数也为奇数，
//       求方案数 mod 998244353。
// 做法：2×2 约束的通解 A[i][j] = x_i ^ y_j ^ ((i-1)(j-1) mod 2)；n 为偶数时行、列奇偶
//       各退化成「全体 x 异或 = 1」「全体 y 异或 = 1」，再除以「全体取反」的 2 倍重复，
//       方案数 = 2^(2n-3) = 2^4093。
// 复杂度：O(log n)
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 998244353;

int main() {
    int n = 2048;
    ll b = 2, e = 2LL * n - 3, r = 1;
    while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; }
    printf("%lld\n", r);   // 618395416
    return 0;
}
