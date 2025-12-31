// 蓝桥杯 2020 省赛 B 组 H · 回文日期
//
// 题意：给定两个 8 位日期串（YYYYMMDD），统计区间 [date1, date2] 内真实存在的回文日期个数。
// 做法：8 位回文形如 y1y2y3y4 m1m2 d1d2，回文要求 m1=y4、m2=y3、d1=y2、d2=y1，
//   所以整串被年份唯一确定 —— 只需枚举年份 1000..9999，由年份反推月、日并校验合法性。
// 复杂度：O(9000)，常数极小。
#include <bits/stdc++.h>
using namespace std;

bool isLeap(int y) { return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0; }

// 合法返回当月天数，非法返回 0
int daysInMonth(int y, int m) {
    static const int d[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (m < 1 || m > 12) return 0;
    if (m == 2 && isLeap(y)) return 29;
    return d[m];
}

int main() {
    int a, b;
    if (scanf("%d %d", &a, &b) != 2) return 0;
    int ans = 0;
    for (int y = 1000; y <= 9999; ++y) {
        int m = (y % 10) * 10 + (y / 10 % 10);        // 月：年份后两位的逆序
        int d = (y / 100 % 10) * 10 + (y / 1000);     // 日：年份前两位的逆序
        if (d < 1 || d > daysInMonth(y, m)) continue; // 月非法时 daysInMonth 返回 0
        int date = y * 10000 + m * 100 + d;
        if (date >= a && date <= b) ++ans;
    }
    printf("%d\n", ans);
    return 0;
}
