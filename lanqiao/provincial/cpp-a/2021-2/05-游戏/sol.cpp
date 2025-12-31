// 蓝桥杯 2021 省赛第二场 C/C++ A 组 · E · 游戏
//
// 题意：先从 1..n 任选一个数写下，之后每步写下上一步那个数的一个约数（不能与已写过的重复），
//       直到写下 1；求 n = 20210509 时的方案数（只有 (1) 的那一种也算）。
// 做法：设 a[x] = 从 x 出发走到 1 的方案数，则 a[1] = 1，a[x] = Σ_{d|x, d<x} a[d]（只累加真约数）。
//       用倍数筛：对 d = 1..n/2，把 a[d] 加到 d 的所有真倍数上，一趟就把全部 a[] 算完；
//       答案 = Σ_{x≤n} a[x]。
// 复杂度：O(n log n) ≈ 3.4×10⁸ 次加法（实测约 6 s）；a 数组 8(n+1) ≈ 161 MB，放堆上。
// 答案：1352184317599
#include <bits/stdc++.h>
using namespace std;

int main() {
    const int n = 20210509;
    vector<unsigned long long> a(n + 1, 0);
    a[1] = 1;
    for (int d = 1; d <= n / 2; ++d) {
        unsigned long long ad = a[d];
        if (!ad) continue;
        for (int m = d + d; m <= n; m += d) a[m] += ad;
    }
    unsigned long long sum = 0;
    for (int x = 1; x <= n; ++x) sum += a[x];
    printf("%llu\n", sum);
    return 0;
}
