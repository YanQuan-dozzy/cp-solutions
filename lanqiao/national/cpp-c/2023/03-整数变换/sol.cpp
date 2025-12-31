// 蓝桥杯 2023 国赛 C/C++ C 组 · C · 整数变换
// 题意：每分钟 n 变为 n 减去自身各位数字之和，问多少分钟后变为 0。
// 做法：直接模拟，数位和用逐位取模累加。n ≤ 1e9。
#include <bits/stdc++.h>
using namespace std;

// 计算 x 的十进制数位和
int digitSum(long long x) {
    int s = 0;
    while (x > 0) {
        s += x % 10;
        x /= 10;
    }
    return s;
}

int main() {
    long long n;
    cin >> n;
    long long minutes = 0;
    while (n > 0) {
        n -= digitSum(n);
        ++minutes;
    }
    cout << minutes << "\n";
    return 0;
}
