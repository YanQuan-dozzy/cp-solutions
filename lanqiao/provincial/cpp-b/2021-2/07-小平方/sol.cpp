// 蓝桥杯 2021 省赛 第二场 C/C++ B 组 · G · 小平方
//
// 题意：给定 n，统计 1 <= v < n 中满足 (v*v mod n) < n/2 的 v 的个数。
// 做法：直接枚举每个 v，算余数后与 n/2 比较；注意比较用 2*rem < n 避免浮点。
//   复杂度 O(n)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n;
    if (scanf("%lld", &n) != 1) return 0;
    long long ans = 0;
    for (long long v = 1; v < n; ++v) {
        long long rem = v * v % n;
        if (2 * rem < n) ++ans;
    }
    printf("%lld\n", ans);
    return 0;
}
