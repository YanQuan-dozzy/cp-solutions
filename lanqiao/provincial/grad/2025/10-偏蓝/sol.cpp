// 蓝桥杯 2025 省赛 研究生组 · J · 偏蓝
//
// 题意：rgb 三分量各取 0..255，蓝色分量严格大于红、绿分量的颜色有多少种。
// 做法：固定 b，红绿各可取 b 种（0..b-1），答案 = Σ_{b=0}^{255} b^2。
// 复杂度：O(1)
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long ans = 0;
    for (int b = 0; b < 256; ++b) ans += 1LL * b * b;
    printf("%lld\n", ans);   // 5559680
    return 0;
}
