// 蓝桥杯 2022 省赛 C/C++ B 组 · A · 九进制转十进制
//
// 题意：把九进制正整数 (2022)_9 转换为十进制。
// 做法：按权展开 2*9^3 + 0*9^2 + 2*9 + 2，用「从高位开始逐位乘 9 再累加」的循环实现。
// 复杂度：O(位数)，常数级。
// 答案：1478
#include <bits/stdc++.h>
using namespace std;

int main() {
    const string s = "2022";  // 待转换的九进制数
    long long v = 0;
    for (char c : s) v = v * 9 + (c - '0');
    cout << v << '\n';  // 1478
    return 0;
}
