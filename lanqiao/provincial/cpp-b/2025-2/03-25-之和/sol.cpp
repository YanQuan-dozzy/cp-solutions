// 蓝桥杯 2025 省赛 第二场 C/C++ B 组 · C · 25 之和
//
// 题意：给定正整数 n，求 n + (n+1) + ... + (n+24)。
// 做法：等差数列求和，25 项，首项 n、末项 n+24，和 = 25 * (n + (n+24)) / 2 = 25n + 300。
// 复杂度：O(1)。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ll n;
    if (scanf("%lld", &n) != 1) return 0;
    printf("%lld\n", 25 * n + 300);
    return 0;
}
