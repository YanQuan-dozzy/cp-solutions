// 蓝桥杯 2024 省赛 C/C++ A 组 D · 成绩统计
//
// 题意：至少要看前 x 个人的成绩，才能从中选出 k 个成绩使方差严格小于 T，求最小的 x（不存在输出 -1）。
// 做法：可行性关于 x 单调，二分 x。固定 x 后把前 x 个成绩排序，最优的 k 个必是排序后的连续一段，
//   滑窗维护区间和与平方和，用整数判据 k*Σv² - (Σv)² < T*k² 避免浮点误差。复杂度 O(n log²n)。
//   注意 T*k² 可达 2.1e19，超过 long long，判据用 __int128。
#include <bits/stdc++.h>
using namespace std;

int n, k;
long long T;
vector<long long> a, b;

bool ok(int x) {
    b.assign(a.begin(), a.begin() + x);
    sort(b.begin(), b.end());
    __int128 sum = 0, sq = 0;
    for (int i = 0; i < x; ++i) {
        sum += b[i];
        sq += (__int128)b[i] * b[i];
        if (i >= k) {
            sum -= b[i - k];
            sq -= (__int128)b[i - k] * b[i - k];
        }
        if (i >= k - 1 && k * sq - sum * sum < (__int128)T * k * k) return true;
    }
    return false;
}

int main() {
    if (scanf("%d %d %lld", &n, &k, &T) != 3) return 0;
    a.resize(n);
    for (int i = 0; i < n; ++i) scanf("%lld", &a[i]);
    if (k > n) { puts("-1"); return 0; }
    if (!ok(n)) { puts("-1"); return 0; }
    int lo = k, hi = n;                     // ok(hi) 已成立，找最小的可行 x
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (ok(mid)) hi = mid; else lo = mid + 1;
    }
    printf("%d\n", lo);
    return 0;
}
