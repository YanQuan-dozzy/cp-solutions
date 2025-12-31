// 蓝桥杯 2026 省赛 C/C++ B 组 · C · 循环右移
//
// 题意：统计长度 N、每个元素都落在 [X, Y] 内，且「任意连续子数组循环右移一次后与原数组一致」的数组个数。
// 做法：取任意相邻两项组成的长度 2 子数组 [a, b]，右移后变成 [b, a]，必须等于 [a, b]，得 a = b；
//       即所有相邻元素相等，整个数组是常数组（充分性：常数组任意子数组右移后显然不变）。
//       故合法数组个数 = 取值范围大小 = max(0, Y - X + 1)，与 N 无关。
// 复杂度：O(T)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        long long N, X, Y;
        scanf("%lld %lld %lld", &N, &X, &Y);  // N 只用来读入，答案与它无关
        printf("%lld\n", Y >= X ? Y - X + 1 : 0LL);
    }
    return 0;
}
