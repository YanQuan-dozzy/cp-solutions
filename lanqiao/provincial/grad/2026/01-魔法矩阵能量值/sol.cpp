// 蓝桥杯 2026 省赛 研究生组 · A · 魔法矩阵能量值
//
// 题意：n×n 矩阵，能量 = i*j*(i+j)，主对角线翻倍，边界减半（只减一次），奇数阶中心 +100，
//       求 13×13 的总能量。
// 做法：逐格按题面顺序模拟；基础值必为偶数，先翻倍再减半不会丢精度。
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
