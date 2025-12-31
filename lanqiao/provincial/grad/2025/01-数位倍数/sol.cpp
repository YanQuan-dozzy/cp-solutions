// 蓝桥杯 2025 省赛 研究生组 · A · 数位倍数
//
// 题意：1..202504 中有多少个数，其数位之和是 5 的倍数。（与 2025 省赛 C 组 A 题同题）
// 做法：直接枚举 40 万个数逐位求和；答案与数位 DP 复核一致。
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
