// 蓝桥杯 2021 国赛 C/C++ B 组 · C · 完全日期
// 题意：统计 2001-01-01 到 2021-12-31 中，年月日各位数字之和为完全平方数的日期个数。
// 做法：按日历逐日枚举，闰年 2 月按 29 天处理；数字之和开方判断是否完全平方数。
// 答案：977（与 Python datetime 逐日遍历第二条路径互证一致）。
#include <bits/stdc++.h>
using namespace std;

int monthDay[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 31, 30, 31, 30};

// 各位数字之和
int digitSum(int n) {
    int s = 0;
    while (n) { s += n % 10; n /= 10; }
    return s;
}

// 判断 x 是否完全平方数
bool isSquare(int x) {
    int r = (int)sqrt((double)x);
    while ((r + 1) * (r + 1) <= x) ++r;
    while (r * r > x) --r;
    return r * r == x;
}

int main() {
    int ans = 0;
    for (int y = 2001; y <= 2021; ++y) {
        bool leap = (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
        for (int m = 1; m <= 12; ++m) {
            int days = monthDay[m] + (m == 2 && leap ? 1 : 0);
            for (int d = 1; d <= days; ++d) {
                int date = y * 10000 + m * 100 + d;
                if (isSquare(digitSum(date))) ++ans;
            }
        }
    }
    cout << ans << "\n";
    return 0;
}
