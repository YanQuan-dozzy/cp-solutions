// 蓝桥杯 2021 省赛 第二场 C/C++ B 组 · F · 特殊年份
//
// 题意：输入 5 个四位年份，统计其中"千位 = 十位 且 个位 = 百位 + 1"的个数。
// 做法：拆出四位数字逐位比较，O(1)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    int ans = 0;
    for (int i = 0; i < 5; ++i) {
        int y;
        if (scanf("%d", &y) != 1) break;
        int q = y / 1000, b = y / 100 % 10, s = y / 10 % 10, g = y % 10;
        if (q == s && g == b + 1) ++ans;
    }
    printf("%d\n", ans);
    return 0;
}
