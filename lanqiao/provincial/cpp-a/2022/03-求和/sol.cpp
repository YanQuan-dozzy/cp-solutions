// 蓝桥杯 2022 省赛 C/C++ A 组 C · 求和
//
// 题意：求 1 + 2 + ... + 20230408。
// 做法：等差数列求和 n(n+1)/2，n = 20230408。
//       同时用逐项累加独立复算一遍，两者必须相同。
// 答案：204634714038436。
// 复杂度：O(1)（复算 O(n) 只用于自检，实际用时约 20 ms）。
#include <bits/stdc++.h>
#include <cassert>
using namespace std;

int main() {
    const long long n = 20230408;
    long long byFormula = (long long)((__int128)n * (n + 1) / 2);
    long long byLoop = 0;
    for (long long i = 1; i <= n; ++i) byLoop += i;  // 自检：暴力累加
    assert(byFormula == byLoop);
    printf("%lld\n", byFormula);
    return 0;
}
