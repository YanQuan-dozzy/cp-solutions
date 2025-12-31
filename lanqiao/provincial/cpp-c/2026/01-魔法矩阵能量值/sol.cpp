// 蓝桥杯 2026 省赛 C/C++ C 组 · A · 魔法矩阵能量值
//
// 题意：n×n 矩阵，能量 = 基础 i·j·(i+j)，主对角线翻倍，边界减半（多次边界只减半一次），
//       奇数阶的中心额外 +100，严格按此顺序计算。求 13×13 矩阵总能量。
// 做法：按规则逐格模拟即可（基础值总是偶数，先翻倍再减半不会出现小数）。
// 复杂度：O(n^2)
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n = 13;
    long long total = 0;
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            long long e = 1LL * i * j * (i + j);
            if (i == j) e *= 2;
            if (i == 1 || i == n || j == 1 || j == n) e /= 2;
            if (n % 2 == 1 && i == (n + 1) / 2 && j == (n + 1) / 2) e += 100;
            total += e;
        }
    }
    printf("%lld\n", total);   // 138966
    return 0;
}
