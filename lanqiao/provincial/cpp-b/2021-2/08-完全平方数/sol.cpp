// 蓝桥杯 2021 省赛 第二场 C/C++ B 组 · H · 完全平方数
//
// 题意：给定 n，求最小的正整数 x 使 n * x 是完全平方数。
// 做法：对 n 质因数分解，指数为奇数的质因子必须各补一个，x 即这些质因子的乘积。
//   试除到 sqrt(n)（n <= 1e12 时只需到 1e6），剩余 >1 的因子必为质数且指数为 1。
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n;
    if (scanf("%lld", &n) != 1) return 0;
    long long x = 1;
    for (long long p = 2; p * p <= n; ++p) {
        int e = 0;
        while (n % p == 0) n /= p, ++e;
        if (e & 1) x *= p;
    }
    if (n > 1) x *= n;  // 剩下的大于 1 的因子本身是质数，指数为 1（奇数）
    printf("%lld\n", x);
    return 0;
}
