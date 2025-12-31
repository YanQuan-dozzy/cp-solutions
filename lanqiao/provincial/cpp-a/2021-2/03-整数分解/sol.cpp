// 蓝桥杯 2021 省赛第二场 C/C++ A 组 · C · 整数分解
//
// 题意：把 2021 有序地拆成 5 个正整数之和，求方案数（1+1+3 与 3+1+1 算两种）。
// 做法：隔板法。n 拆成 k 个正整数之和的有序方案数 = C(n−1, k−1)，故答案为 C(2020,4)。
//       用 C(2020,i) = C(2020,i−1)·(2020−i+1)/i 逐步递推，每一步都是整数，不会丢精度。
// 复杂度：O(k)，k = 4 次乘除。
// 答案：691677274345
#include <bits/stdc++.h>
using namespace std;

int main() {
    const int n = 2021, k = 5;              // 求 C(n-1, k-1)
    long long r = 1;
    for (int i = 1; i <= k - 1; ++i) r = r * (n - i) / i;
    printf("%lld\n", r);
    return 0;
}
