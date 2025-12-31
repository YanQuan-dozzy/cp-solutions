// 蓝桥杯 2025 国赛 C/C++ C 组 · C · 铺设能源管道
// 题意：找 M ≥ N，使 M 的数位和最小；数位和相同时取最小的 M。
// 做法：正整数数位和最小为 1，而数位和为 1 的数恰为 10 的幂；故答案是不小于 N 的最小 10 的幂。
// 复杂度 O(log N)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n;
    cin >> n;
    long long m = 1;
    while (m < n) m *= 10;
    cout << m << "\n";
    return 0;
}
