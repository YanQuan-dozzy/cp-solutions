// 蓝桥杯 2021 省赛第二场 C/C++ A 组 · A · 双阶乘
//
// 题意：n!! 表示不超过 n 且与 n 同奇偶的所有正整数之积，求 2021!! 的十进制末 5 位。
// 做法：从 1 开始步长 2 累乘，边乘边对 100000 取模（乘法取模可以随时进行）。
//       乘数全是奇数 ⇒ 乘积恒为奇数，末位不会是 0，所以 mod 100000 就是末 5 位，
//       不存在「先剥掉末尾的 0 再取模」的问题。
// 复杂度：O(n)，2021!! 共 1011 次乘法。
// 答案：59375
#include <bits/stdc++.h>
using namespace std;

int main() {
    const long long MOD = 100000;
    long long p = 1;
    for (int i = 1; i <= 2021; i += 2) p = p * i % MOD;
    printf("%05lld\n", p);
    return 0;
}
