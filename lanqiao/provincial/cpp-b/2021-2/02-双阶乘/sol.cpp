// 蓝桥杯 2021 省赛 第二场 C/C++ B 组 · B · 双阶乘
//
// 题意：n!! 表示不超过 n 且与 n 奇偶性相同的所有正整数的乘积，求 2021!! 的末 5 位。
// 做法：只保留下 5 位，边乘边对 100000 取模（模数与被乘数互素与否都成立，因为取模是环同态）。
//   2021!! = 1*3*5*...*2021，共 1011 个奇数因子，O(n)。
// 答案：59375
#include <bits/stdc++.h>
using namespace std;

const int MOD = 100000;

int main() {
    int ans = 1;
    for (int i = 1; i <= 2021; i += 2) ans = (int)((long long)ans * i % MOD);
    printf("%d\n", ans);
    return 0;
}
