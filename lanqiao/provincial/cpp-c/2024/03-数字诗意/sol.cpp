// 蓝桥杯 2024 省赛 C/C++ C 组 · C · 数字诗意
//
// 题意：能被表示成至少两个连续正整数之和的数「蕴含诗意」。给 n 个数，求最少删几个使剩下的都有诗意。
// 做法：经典结论——不能表示为连续正整数之和的数恰好是 2 的幂（含 1）。
//       所以只需统计不是 2 的幂的个数（把它们全删掉），即答案 = 不是 2 的幂的个数。
// 复杂度：O(n log A)
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    long long bad = 0;
    for (int i = 0; i < n; ++i) {
        long long x;
        scanf("%lld", &x);
        bool pow2 = (x & (x - 1)) == 0;      // 1 也是 2 的幂，同样无法表示
        if (pow2) ++bad;
    }
    printf("%lld\n", bad);
    return 0;
}
