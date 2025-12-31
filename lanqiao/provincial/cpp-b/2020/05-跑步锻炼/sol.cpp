// 蓝桥杯 2020 省赛 B 组（第二场）D · 跑步锻炼
//
// 题意：2000-01-01（周六）到 2020-10-01（周四）含首尾，
//   平时每天跑 1 km；若当天是周一或者是某月 1 日则跑 2 km（两者同时满足也只跑 2 km，
//   不是 3 km——这是最容易多算的地方）。求总里程。
//
// 做法：逐日模拟，维护年、月、日、星期几。闰年 2 月 29 天。
// 复杂度 O(天数) ≈ 7580 天。
// 答案：8879
#include <bits/stdc++.h>
using namespace std;

int main() {
    auto isLeap = [](int y) {
        return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0;
    };
    const int dim[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    int y = 2000, m = 1, d = 1, week = 6;   // 2000-01-01 是周六，用 1..7 表示周一..周日
    long long total = 0;

    while (true) {
        total += (week == 1 || d == 1) ? 2 : 1;      // 周一或月初，只加一次
        if (y == 2020 && m == 10 && d == 1) break;

        int days = dim[m] + (m == 2 && isLeap(y) ? 1 : 0);
        if (++d > days) { d = 1; if (++m > 12) { m = 1; ++y; } }
        week = week % 7 + 1;
    }
    cout << total << '\n';
    return 0;
}
