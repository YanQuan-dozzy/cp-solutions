// 蓝桥杯 2021 省赛 第二场 C/C++ B 组 · D · 整数分解
//
// 题意：把 2021 写成 5 个正整数之和，顺序不同算不同方案，求方案数。
// 做法：有序拆分，即隔板法 C(2021-1, 5-1) = C(2020, 4)；用 long long 连乘连除。
// 答案：691677274345（= 2020*2019*2018*2017/24）
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n = 2020, k = 4, ans = 1;
    for (long long i = 1; i <= k; ++i) {
        ans = ans * (n - i + 1) / i;  // 逐项约分，保证整除
    }
    printf("%lld\n", ans);
    return 0;
}
