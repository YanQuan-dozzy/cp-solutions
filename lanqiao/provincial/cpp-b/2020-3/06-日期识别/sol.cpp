// 蓝桥杯 2020 省赛 第三场 C/C++ B 组 · F · 日期识别
// 组别：C/C++ A 组 · C/C++ B 组（洛谷 P8722）
//
// 题意：输入英文形式日期（月份前三字母首字母大写 + 两位日期，如 Feb08），
//       输出数字形式「月 日」，两个整数都不带前导 0。
// 做法：前三字符查表得月份，后两字符转成整数得到日；直接输出。
// 复杂度：O(1)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    static const char *M[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
                              "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
    string s;
    if (!(cin >> s)) return 0;
    int mon = 0;
    for (int i = 0; i < 12; ++i)
        if (s.compare(0, 3, M[i]) == 0) mon = i + 1;
    int day = stoi(s.substr(3, 2));   // "08" -> 8（前导 0 自动忽略）
    printf("%d %d\n", mon, day);
    return 0;
}
