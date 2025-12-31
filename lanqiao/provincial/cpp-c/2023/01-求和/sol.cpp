// 蓝桥杯 2023 省赛 C/C++ C 组 · A · 求和
//
// 题意：求 1 + 2 + ... + 20230408。
// 做法：等差数列求和 n(n+1)/2。
// 复杂度：O(1)
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n = 20230408;
    printf("%lld\n", n * (n + 1) / 2);   // 204634714038436
    return 0;
}
