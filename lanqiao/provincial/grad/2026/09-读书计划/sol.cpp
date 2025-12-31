// 蓝桥杯 2026 省赛 研究生组 · I · 读书计划
//
// 题意：2026 页，周一到周五每天最多 5 页，周六周日每天最多 15 页，从周一开始，求最少天数。
// 做法：一周 25+30 = 55 页。模拟：36 周 = 252 天读 1980 页，剩 46 页；第 37 周周一到周五读
//       25 页（2005），周六 15 页（2020），周日再 15 页读完 => 259 天。
// 复杂度：O(1)
#include <bits/stdc++.h>
using namespace std;

int main() {
    const int PAGES = 2026;
    int read = 0, day = 0;
    while (read < PAGES) {
        ++day;
        int weekday = (day - 1) % 7;                 // 0 = 周一
        read += (weekday >= 5) ? 15 : 5;
    }
    printf("%d\n", day);                             // 259
    return 0;
}
