// 蓝桥杯 2020 省赛 B 组（第二场）G · 回文日期
//
// 题意：给一个 8 位合法日期 N，求「严格晚于 N」的下一个回文日期，以及下一个 ABABBABA 型回文日期。
//
// 做法：回文日期的后 4 位完全由年份决定，所以枚举 1000..9999 年即可（共 9000 个）。
//   把年份 y 写成 4 位 b[0..3]，则回文串为 b0 b1 b2 b3 b3 b2 b1 b0，
//   对应月份 = b3b2，日期 = b1b0。
//   ABABBABA 型要求年份本身是 ABAB，即 b0 == b2 且 b1 == b3。
#include <bits/stdc++.h>
using namespace std;

static bool isLeap(int y) { return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0; }

static int daysIn(int y, int m) {
    static const int d[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (m == 2 && isLeap(y)) return 29;
    return d[m];
}

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;

    int ans1 = -1, ans2 = -1;
    for (int y = 1000; y <= 9999; ++y) {
        int b0 = y / 1000, b1 = y / 100 % 10, b2 = y / 10 % 10, b3 = y % 10;
        int m = b3 * 10 + b2;
        int d = b1 * 10 + b0;
        if (m < 1 || m > 12 || d < 1 || d > daysIn(y, m)) continue;

        int v = y * 10000 + m * 100 + d;
        if (v <= N) continue;                        // 「之后」= 严格大于

        if (ans1 == -1 || v < ans1) ans1 = v;
        if (b0 == b2 && b1 == b3 && (ans2 == -1 || v < ans2)) ans2 = v;
    }
    // 年份固定 4 位、首位为 1..9，8 位日期不会有前导零，直接用 %d 输出即可
    printf("%d\n%d\n", ans1, ans2);
    return 0;
}
