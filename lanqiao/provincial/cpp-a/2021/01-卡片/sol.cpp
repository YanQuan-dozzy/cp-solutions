// 蓝桥杯 2021 省赛 C/C++ A 组 · A · 卡片
// 题意：共有 k 种卡片，每位同学拿两张（可以为同一种，不考虑顺序），任意两位同学的组合不同。
//       给 n 位同学发卡片，最少需要几种卡片（求最小的 k）。
// 做法：k 种卡片能给出的不同组合数 = C(k,2) + k = k(k+1)/2（含两张同种），
//       单调递增，二分最小的 k 使 k(k+1)/2 >= n。
// 复杂度：O(log n)，n <= 1e9 时 k <= 44721，64 位整数内无溢出。样例 n = 6 时答案 3。
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n;
    if (!(cin >> n)) return 0;
    long long lo = 1, hi = 1;
    while (hi * (hi + 1) / 2 < n) hi *= 2;
    while (lo < hi) {
        long long mid = (lo + hi) / 2;
        if (mid * (mid + 1) / 2 >= n)
            hi = mid;
        else
            lo = mid + 1;
    }
    cout << lo << '\n';
    return 0;
}
