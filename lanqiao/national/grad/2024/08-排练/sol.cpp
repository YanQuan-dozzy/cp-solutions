// 蓝桥杯 2024 国赛 研究生组 · H · 排练
// 条件：相邻三人满足 后一段间距 ≤ 2 × 前一段间距。
// 给定左侧间距 L 与原有人间距 D，把 D 拆成 k 段正间距 d1..dk：
//   d1 ≤ 2L，d_j ≤ 2 d_{j-1}。
// 贪心：先求最少可行分段数 k（k 段按翻倍增长的最大可达跨度为 2L(2^k−1)），
// 插入人数 k−1；同一段内让末段间距尽可能大——末段是下一段的左侧间距，
// 越大对后续越宽松，局部取最大不会使后续变差。
// 末段最大值用反向最小链（每段 ceil 减半）+ 二分求得。
// 复杂度 O(n log A)：每段段数 k=O(log A)，二分 O(log A)。
#include <bits/stdc++.h>
using namespace std;

// 末段为 v 时，反向每段取 ceil(减半) 的最小总跨度；首段超 2L 则不可行
long long minSum(long long v, int k, long long L) {
    vector<long long> e(k);
    e[k - 1] = v;
    for (int j = k - 2; j >= 0; --j) e[j] = (e[j + 1] + 1) / 2;
    if (e[0] > 2 * L) return LLONG_MAX;
    long long s = 0;
    for (long long x : e) s += x;
    return s;
}

// k 段每段翻倍能覆盖的最大跨度（达到 D 即可提前停止，避免溢出）
long long maxReach(int k, long long L, long long D) {
    long long cap = 2 * L, total = 0;
    for (int i = 0; i < k; ++i) {
        total += cap;
        if (total >= D) return total;
        cap *= 2;
    }
    return total;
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
        while (D > maxReach(k, L, D)) ++k;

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
