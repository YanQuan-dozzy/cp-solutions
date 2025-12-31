// 蓝桥杯 2025 国赛 研究生组 · C · 铺设能源管道
// 题意：找 M>=N，使 M 的数位和最小；并列取最小 M。
// 做法：正整数数位和最小为 1，而数位和为 1 的数恰是 10 的幂（1,10,100,...）。
//       因此答案就是不小于 N 的最小 10 的幂。
// 复杂度：O(log N)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long N;
    cin >> N;
    long long p = 1;
    while (p < N) p *= 10;
    cout << p << "\n";
    return 0;
}
