// 蓝桥杯 2025 国赛 研究生组 · I · 山峰子序列（洛谷 P15442）
// 题意：最长子序列 T 可划分成若干首尾相接的“山峰块”：每块长度为奇数，中点为峰，
//       左半段严格递增、右半段严格递减，且峰左右两侧元素个数相等。
//
// 状态设计（按当前所选子序列的阶段记录臂长）：
//   up[u]   ：以 i 结尾、当前处于某块上升段，左臂已有 u 个元素（不含峰）的最长前缀长度；
//   pk[u]  ：以 i 为峰顶、左臂 u 个元素的最长前缀长度；
//   dn[d]   ：以 i 结尾、当前处于下降段，距闭合还差 d 个右臂元素的最长前缀长度；
//   closed  ：以 i 结尾、前面的块已完整闭合的最长前缀长度（可作为下一块上升段的起点）。
//
// 转移（j < i）：
//   up[1]            = max(1, closed[j] + 1)                 // 新块上升段起点
//   up[u]            = up[j][u-1] + 1，要求 a_j < a_i        // 延续上升
//   pk[u]            = up[j][u]   + 1，要求 a_j < a_i        // 到达峰顶
//   dn[d]            = max(dn[j][d+1], pk[j][d+1]) + 1，要求 a_j > a_i
//                                                          // 延续下降 / 峰顶后首次下降
//   dn[0] 闭合块，更新 closed。
// 每层用 Fenwick 树按值维护前缀（上升，a_j < a_i）/ 后缀（下降，a_j > a_i）最大值。
// 复杂度：O(n² log n)，n ≤ 2000；空间 O(n²)。
#include <bits/stdc++.h>
using namespace std;

using int64 = long long;

// 前缀最大值 Fenwick
struct BIT {
    int n;
    vector<int> t;
    BIT(int n = 0) : n(n), t(n + 2, -1) {}
    void upd(int i, int v) {
        for (; i <= n; i += i & -i) t[i] = max(t[i], v);
    }
    int qry(int i) const {
        int r = -1;
        for (; i > 0; i -= i & -i) r = max(r, t[i]);
        return r;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;

    if (n < 3) { cout << 0 << '\n'; return 0; }

    // 离散化数值
    vector<int> vals = a;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int m = (int)vals.size();
    vector<int> rank(n);
    for (int i = 0; i < n; ++i)
        rank[i] = int(lower_bound(vals.begin(), vals.end(), a[i]) - vals.begin()) + 1;

    // upBit[u]：上升段第 u 层，按值前缀最大；fallBit[u]：峰/下降第 u 层，按值后缀最大
    vector<BIT> upBit(n + 2, BIT(m));
    vector<BIT> fallBit(n + 2, BIT(m));

    int bestClosed = -1;   // 已闭合块前缀的最长长度
    int ans = 0;

    for (int i = 0; i < n; ++i) {
        int r = rank[i];
        int rev = m - r + 1;

        vector<int> up(n + 2, -1), pk(n + 2, -1), dn(n + 2, -1);

        // 上升段第 1 层：新开一块（接在已闭合前缀之后，或从头开始）
        up[1] = (bestClosed >= 0 ? bestClosed + 1 : 1);

        // 延续上升
        for (int u = 2; u <= i + 1; ++u) {
            int v = upBit[u - 1].qry(r - 1);
            if (v >= 0) up[u] = v + 1;
        }
        // 到达峰顶
        for (int u = 1; u <= i + 1; ++u) {
            int v = upBit[u].qry(r - 1);
            if (v >= 0) pk[u] = v + 1;
        }
        // 下降段：deficit d，来源层 d+1
        for (int d = 0; d <= i; ++d) {
            int v = fallBit[d + 1].qry(rev - 1);   // a_j > a_i
            if (v >= 0) dn[d] = v + 1;
        }

        // dn[0] 表示右臂已与左臂等长，块闭合
        if (dn[0] >= 0) {
            bestClosed = max(bestClosed, dn[0]);
            ans = max(ans, dn[0]);
        }

        // 把本端点各层状态写入 Fenwick，供后续元素转移
        for (int u = 1; u <= i + 1; ++u) {
            if (up[u] >= 0) upBit[u].upd(r, up[u]);
            int fv = max(pk[u], dn[u]);
            if (fv >= 0) fallBit[u].upd(rev, fv);
        }
    }

    cout << ans << '\n';
    return 0;
}
