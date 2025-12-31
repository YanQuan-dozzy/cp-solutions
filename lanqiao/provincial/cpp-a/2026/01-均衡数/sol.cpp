// 蓝桥杯 2026 省赛 C/C++ A 组 · A · 均衡数
// 组别：C/C++ A 组
// 洛谷 P16224  https://www.luogu.com.cn/problem/P16224
// 题意：找一个二进制表示（无前导 0）中 0 与 1 数量相同的正整数 x，使 |T - x| 最小（T = 2026202620262026），
//       距离并列时取较小的 x。结果填空，直接输出答案。
// 做法：均衡数的二进制长度必为偶数。T 位于 2^50 与 2^51 之间，只需比较两个候选：
//       50 位均衡数中最大的（2^50 - 2^25）与 52 位均衡数中最小的（2^51 + 2^25 - 1）。
//       后者离 T 更近，答案即 2251799847239679。
// 复杂度：O(1)
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    const ll T = 2026202620262026LL;

    ll best50 = (1LL << 50) - (1LL << 25);        // 50 位最大均衡数
    ll best52 = (1LL << 51) + (1LL << 25) - 1;    // 52 位最小均衡数

    ll x = (llabs(T - best50) <= llabs(T - best52)) ? best50 : best52;
    printf("%lld\n", x);                          // 2251799847239679
    return 0;
}
