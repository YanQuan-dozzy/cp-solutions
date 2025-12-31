// 蓝桥杯 2023 国赛 C/C++ C 组 · A · 跑步计划（结果填空）
// 题意：2023 年中，若某天的月/日/星期中出现数字 1，则跑 5 千米，否则跑 1 千米，求总里程。
// 做法：枚举 2023 年 365 天，月、日转字符串判 '1'；2023-01-01 为周日，按递推求星期，周一记为含 1。
// 答案：1333 千米（命中含 1 的天数 242，总里程 = 365 + 4×242 = 1333）。
#include <bits/stdc++.h>
using namespace std;

int main() {
    int dim[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int wd = 6;  // 2023-01-01 是周日；周一=0 ... 周日=6
    long long total = 0;
    int hit = 0;
    for (int m = 1; m <= 12; ++m) {
        for (int d = 1; d <= dim[m]; ++d) {
            bool one = to_string(m).find('1') != string::npos ||
                       to_string(d).find('1') != string::npos ||
                       wd == 0;  // 星期一
            if (one) ++hit;
            total += one ? 5 : 1;
            wd = (wd + 1) % 7;
        }
    }
    cout << total << "\n";
    return 0;
}
