// 蓝桥杯 2023 省赛 C/C++ B 组 C · 冶炼金属
//
// 题意：对每条记录 (A, B)，转换率 V 必须满足 floor(A / V) = B；求满足全部记录的 V 的最小值与最大值。
// 做法：floor(A / V) = B  <=>  B <= A / V < B + 1  <=>  A / (B + 1) < V <= A / B
//   故每条记录给出区间 [A/(B+1) + 1, A/B]，全部取交集，左端点取 max、右端点取 min。
//   复杂度 O(N)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    long long lo = 1, hi = LLONG_MAX;
    for (int i = 0; i < n; ++i) {
        long long a, b;
        scanf("%lld %lld", &a, &b);
        lo = max(lo, a / (b + 1) + 1);   // floor(a / V) <= b  =>  V >= a/(b+1) + 1
        hi = min(hi, a / b);             // floor(a / V) >= b  =>  V <= a/b
    }
    printf("%lld %lld\n", lo, hi);
    return 0;
}
