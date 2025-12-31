// 蓝桥杯 2024 省赛 C/C++ A 组 H · 艺术与篮球
//
// 题意：把日期写成 YYYYMMDD 八位数字，按「零13 一1 二2 三3 四5 五4 六4 七2 八2 九2」累加笔画数，
//   笔画数 > 50 去打篮球。统计 2000-01-01 到 2024-04-13（含两端）共有多少天打篮球。
// 做法：逐年逐月逐日枚举日期，算 8 位数字的笔画和，与 50 比较计数。
// 复杂度：O(天数) ≈ 8877，O(1)。
// 答案：3228
#include <bits/stdc++.h>
using namespace std;

int main() {
    // 笔画表：数字 d 的笔画数
    const int stroke[10] = {13, 1, 2, 3, 5, 4, 4, 2, 2, 2};
    auto isLeap = [](int y) { return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0; };
    auto daysIn = [&](int y, int m) {
        static const int t[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        return (m == 2 && isLeap(y)) ? 29 : t[m - 1];
    };
    auto strokeOf = [&](int y, int m, int d) {
        int s[8] = {y / 1000, y / 100 % 10, y / 10 % 10, y % 10, m / 10, m % 10, d / 10, d % 10};
        int sum = 0;
        for (int i = 0; i < 8; ++i) sum += stroke[s[i]];
        return sum;
    };

    long long ans = 0;
    for (int y = 2000; y <= 2024; ++y)
        for (int m = 1; m <= 12; ++m)
            for (int d = 1; d <= daysIn(y, m); ++d) {
                if (y == 2024 && (m > 4 || (m == 4 && d > 13))) continue;   // 截止 2024-04-13
                if (strokeOf(y, m, d) > 50) ++ans;
            }
    printf("%lld\n", ans);
    return 0;
}
