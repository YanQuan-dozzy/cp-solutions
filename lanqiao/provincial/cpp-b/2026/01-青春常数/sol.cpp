// 蓝桥杯 2026 省赛 C/C++ B 组 · A · 青春常数
//
// 题意：给定 N = 2026202520242023，统计整数对 (x, y) 的个数，满足 x + y = N 且 0 <= x < y。
// 做法：由 y = N - x，条件 x < y 等价于 x < N/2；N 为奇数，故 x 取 0..(N-1)/2，
//       共 (N+1)/2 个。程序直接按该式子算，不枚举（枚举需 1e15 次）。
// 复杂度：O(1)。
// 答案：1013101260121012
#include <bits/stdc++.h>
using namespace std;

int main() {
    const long long N = 2026202520242023LL;
    // x 从 0 枚举到 (N-1)/2，共 (N+1)/2 个；N 为奇数时不会被 2 整除
    long long ans = (N + 1) / 2;
    printf("%lld\n", ans);  // 1013101260121012
    return 0;
}
