// 蓝桥杯 2020 省赛 B 组（第一场）B · 纪念日
//
// 题意：从 1921 年 7 月 23 日 12:00 到 2020 年 7 月 1 日 12:00，共包含多少分钟。
//
// 做法：两端都是中午 12 点，「是否含端点」不影响结果，只需算出两个日期的天数差，
//   乘 1440 即可。逐日推进最不容易错。
// 答案：52038720
#include <bits/stdc++.h>
using namespace std;

static bool isLeap(int y) { return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0; }

int main() {
    const int dim[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int y = 1921, m = 7, d = 23;
    long long days = 0;

    while (!(y == 2020 && m == 7 && d == 1)) {
        int md = dim[m] + (m == 2 && isLeap(y) ? 1 : 0);
        if (++d > md) { d = 1; if (++m > 12) { m = 1; ++y; } }
        ++days;
    }
    printf("%lld\n", days * 1440);
    return 0;
}
