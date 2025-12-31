// 蓝桥杯 2023 省赛 C/C++ B 组 B · 01 串的熵
//
// 题意：长度 n = 23333333 的 01 串信息熵为 11625907.5798，且 0 比 1 少，求 0 的出现次数。
// 做法：设 0 有 c0 个、1 有 c1 = n - c0 个，p = c0/n，则 H = -c0*p*log2(p) - c1*(1-p)*log2(1-p)；
//   枚举 c0 = 1..n/2，取使 |H - 目标| 最小的 c0。
//   复杂度 O(n)。答案：11027421
#include <bits/stdc++.h>
using namespace std;

int main() {
    const int n = 23333333;
    const double target = 11625907.5798;
    int best = 0;
    double bestDiff = 1e18;
    for (int c0 = 1; c0 * 2 < n; ++c0) {   // 0 的个数比 1 少
        int c1 = n - c0;
        double p0 = (double)c0 / n, p1 = (double)c1 / n;
        double H = -c0 * p0 * log2(p0) - c1 * p1 * log2(p1);
        double diff = fabs(H - target);
        if (diff < bestDiff) {
            bestDiff = diff;
            best = c0;
        }
    }
    cout << best << '\n';
    return 0;
}
