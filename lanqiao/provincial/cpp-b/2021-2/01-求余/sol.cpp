// 蓝桥杯 2021 省赛 第二场 C/C++ B 组 · A · 求余
//
// 题意：求 2021 % 20 的值（% 为求余运算符）。
// 做法：2021 = 101 * 20 + 1，余数为 1；直接让程序算一遍即可。
// 答案：1
#include <bits/stdc++.h>
using namespace std;

int main() {
    printf("%d\n", 2021 % 20);
    return 0;
}
