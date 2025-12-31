// 蓝桥杯 2020 省赛 C/C++ A 组 · F · 回文日期
//
// 题意：给定两个 8 位数字日期 d1 <= d2，统计 [d1, d2] 中 8 位数字表示本身回文的日期个数。
// 做法：合法的回文日期完全由年份决定——把 4 位年份倒过来就是 mmdd。枚举年份
//       y1..y2，构造 mmdd，校验月份 1..12 且日期不超过该月天数，再用整数比较落在区间内。
// 复杂度 O((y2 - y1 + 1) * 4)，年份最多 9000 个。
#include <bits/stdc++.h>
using namespace std;

bool isLeap(int y) { return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0; }

int daysIn(int y, int m) {
    static const int t[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    return m == 2 ? (isLeap(y) ? 29 : 28) : t[m];
}

int main() {
    int d1, d2;
    if (!(cin >> d1 >> d2)) return 0;
    int y1 = d1 / 10000, y2 = d2 / 10000, ans = 0;
    for (int y = y1; y <= y2; ++y) {
        int md = 0;
        for (int t = y; t; t /= 10) md = md * 10 + t % 10;  // 年份倒序 → mmdd
        int m = md / 100, d = md % 100;
        if (m < 1 || m > 12 || d < 1 || d > daysIn(y, m)) continue;
        int date = y * 10000 + md;
        if (date >= d1 && date <= d2) ++ans;
    }
    printf("%d\n", ans);
    return 0;
}
