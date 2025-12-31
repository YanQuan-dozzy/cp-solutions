// 蓝桥杯 2026 省赛 C/C++ A 组 · B · 量子 2048
// 组别：C/C++ A 组
// 洛谷 P16225  https://www.luogu.com.cn/problem/P16225
// 题意：统计满足「每行 Q 的个数为奇数、每列 Q 的个数为奇数、任意 2x2 子块 Q 的个数为奇数」的
//       2048 x 2048 的 0/1 矩阵个数，对 998244353 取模。结果填空。
// 做法：设矩阵 A（Q 记 1，L 记 0），把 2x2 约束写成差分形式：
//       D[i][j] = A[i][j] xor A[i][j+1]，则约束等价于 D[i+1][j] = D[i][j] xor 1，
//       于是 A 的通解为 A[i][j] = x_i xor y_j xor ((i-1)(j-1) & 1)。
//       行奇偶 = Y xor ((i-1) 为奇数时的 (n/2 & 1))，列奇偶同理；
//       n = 2048 时 n/2 = 1024 为偶，故行、列奇偶约束各退化为「全体 x 异或 = 1」「全体 y 异或 = 1」。
//       (x, y) 与 (x 全体取反, y 全体取反) 给出同一矩阵，且 n 为偶数时这个对换不改变奇偶，
//       所以方案数 = 2^(n-1) * 2^(n-1) / 2 = 2^(2n-3) = 2^4093。
// 复杂度：O(log n)
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const ll MOD = 998244353;

ll qpow(ll b, ll e) {
    ll r = 1 % MOD;
    b %= MOD;
    while (e) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    int n = 2048;                 // 阵列边长
    printf("%lld\n", qpow(2, 2LL * n - 3));   // 2^4093 mod 998244353 = 618395416
    return 0;
}
