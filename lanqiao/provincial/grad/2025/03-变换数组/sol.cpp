// 蓝桥杯 2025 省赛 研究生组 · C · 变换数组
//
// 题意：数组 a，做 m 次变换，每次 a_i <- a_i * bitCount(a_i)，输出最终数组。
// 做法：直接模拟；a_i <= 1000、m <= 5，乘积最大约 1e8，用 long long。
// 复杂度：O(nm)
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<ll> a(n);
    for (auto& x : a) scanf("%lld", &x);
    int m;
    scanf("%d", &m);
    while (m--) {
        for (auto& x : a) x *= __builtin_popcountll((unsigned long long)x);
    }
    for (int i = 0; i < n; ++i) printf("%lld%c", a[i], i + 1 == n ? '\n' : ' ');
    return 0;
}
