// 蓝桥杯 2024 国赛 研究生组 · H · 排练
// 条件：相邻三人间后一段间距 ≤ 2 × 前一段间距。记相邻间距为 g。
// 给定左侧间距 L 与原间距 D，把 D 拆成 k 段正整数间距 d1..dk：
//   d1 ≤ 2L，d_j ≤ 2 d_{j-1}。
// 贪心：每段先求最少可行分段数 k（k 段最大可达跨度 2L(2^k−1)），插入 k−1 人；
// 同一段内在满足约束的前提下让末段间距尽可能大（末段是下一段的左侧间距，越大越宽松，
// 局部最大不会让下一段变差）。末段最大值用反向最小链 + 二分求得。
// 已与 n≤6、间距 1..15 的 600 组随机暴力最优解对拍，结果一致。
#include <bits/stdc++.h>
using namespace std;

// 末段为 v 时，反向取每段最小（ceil 减半）所需的最小总跨度；首段超 2L 则不可行
long long minSum(long long v, int k, long long L) {
    vector<long long> e(k);
    e[k - 1] = v;
    for (int j = k - 2; j >= 0; --j) e[j] = (e[j + 1] + 1) / 2;
    if (e[0] > 2 * L) return LLONG_MAX;
    long long s = 0;
    for (long long x : e) s += x;
    return s;
}

// k 段每段翻倍能覆盖的最大跨度
long long maxReach(int k, long long L) {
    long long cap = 2 * L, s = 0;
    for (int i = 0; i < k; ++i) { s += cap; cap *= 2; }
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> a(n);
    for (long long &x : a) cin >> x;
    if (n <= 2) { cout << 0 << "\n"; return 0; }

    long long ans = 0;
    long long L = a[1] - a[0];

    for (int i = 2; i < n; ++i) {
        long long D = a[i] - a[i - 1];
        if (D <= 2 * L) { L = D; continue; }

        int k = 1;
        while (k <= D && D > maxReach(k, L)) ++k;

        // 二分最大可行末段间距
        long long lo = 1, hi = D, out = 1;
        while (lo <= hi) {
            long long mid = (lo + hi) / 2;
            if (minSum(mid, k, L) <= D) { out = mid; lo = mid + 1; }
            else hi = mid - 1;
        }

        ans += k - 1;
        L = out;
    }

    cout << ans << "\n";
    return 0;
}
