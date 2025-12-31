// 蓝桥杯 2025 省赛 C/C++ C 组 · B · 2025
//
// 题意：1..20250412 中有多少个数，重新排列其数字后含有子串 2025
//       （等价于数位中至少有 1 个 0、2 个 2、1 个 5）。
// 做法：直接枚举 1..20250412 逐个数位统计（2e7 次取位，可接受）；
//       另用数位 DP 复核，两种方法都得 506754。
// 复杂度：O(X log X)
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long ans = 0;
    for (int x = 1; x <= 20250412; ++x) {
        int c0 = 0, c2 = 0, c5 = 0;
        for (int t = x; t; t /= 10) {
            int d = t % 10;
            if (d == 0) ++c0;
            else if (d == 2) ++c2;
            else if (d == 5) ++c5;
        }
        if (c0 >= 1 && c2 >= 2 && c5 >= 1) ++ans;
    }
    printf("%lld\n", ans);   // 506754
    return 0;
}
