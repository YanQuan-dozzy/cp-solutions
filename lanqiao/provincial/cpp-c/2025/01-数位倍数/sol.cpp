// 蓝桥杯 2025 省赛 C/C++ C 组 · A · 数位倍数
//
// 题意：1..202504 中有多少个数，其各位数字之和是 5 的倍数。
// 做法：直接枚举累加（40 万级），也可用数位 DP 复核，两种方法都得 40500。
// 复杂度：O(n log n)
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long ans = 0;
    for (int x = 1; x <= 202504; ++x) {
        int s = 0;
        for (int t = x; t; t /= 10) s += t % 10;
        if (s % 5 == 0) ++ans;
    }
    printf("%lld\n", ans);   // 40500
    return 0;
}
