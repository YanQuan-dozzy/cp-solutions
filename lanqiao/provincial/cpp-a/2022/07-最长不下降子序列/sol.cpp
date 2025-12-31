// 蓝桥杯 2022 省赛 C/C++ A 组 G · 最长不下降子序列
//
// 题意：把数组中连续 K 个数改成同一个任意值，使最长不下降子序列尽量长，输出最大长度。
// 做法：设 f[j] = 以 j 结尾的 LNDS 长度，g[k] = 以 k 开头的 LNDS 长度（都靠树状数组
//       O(n log n) 求出）。最终的最长不下降子序列 = 「左段（下标 < 区间）+ K 个相同值 v +
//       右段（下标 > 区间）」，左段末元素下标 j、右段首元素下标 k 需 A[j] <= v <= A[k]，
//       且区间占满 j、k 之间的 K 个位置，即 j <= k-K-1。
//       于是答案为 max{ f[j] + K + g[k] : j <= k-K-1, A[j] <= A[k] }，
//       按 k 递增把 j = k-K-1 的 f 值插入树状数组（按值前缀取 max）再查询即可。
//       另需考虑左段/右段为空（区间贴边）以及整段都被修改的情况，用 K、K+f、K+g 兜底。
// 复杂度：O(n log n)。
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;
int n, K, A[MAXN], f[MAXN], g[MAXN], M;
int rk[MAXN];  // 离散化后的值（1..M）

struct BIT {  // 前缀最大值
    int t[MAXN];
    void init(int m) { for (int i = 0; i <= m + 1; ++i) t[i] = 0; }
    void upd(int i, int v) {
        for (; i <= M; i += i & -i) t[i] = max(t[i], v);
    }
    int qry(int i) {
        int r = 0;
        for (; i > 0; i -= i & -i) r = max(r, t[i]);
        return r;
    }
} bit;

int main() {
    scanf("%d %d", &n, &K);
    vector<int> vals;
    vals.reserve(n);
    for (int i = 1; i <= n; ++i) {
        scanf("%d", &A[i]);
        vals.push_back(A[i]);
    }
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    M = vals.size();
    for (int i = 1; i <= n; ++i) rk[i] = lower_bound(vals.begin(), vals.end(), A[i]) - vals.begin() + 1;

    // f[i]：以 i 结尾的 LNDS
    bit.init(M);
    for (int i = 1; i <= n; ++i) {
        f[i] = bit.qry(rk[i]) + 1;
        bit.upd(rk[i], f[i]);
    }
    // g[i]：以 i 开头的 LNDS，等价于从右往左的「不上升」，把值反转后同样用前缀 max
    bit.init(M);
    for (int i = n; i >= 1; --i) {
        int rev = M + 1 - rk[i];
        g[i] = bit.qry(rev) + 1;      // 原值 >= A[i] <=> rev' <= M+1-rk[i]
        bit.upd(rev, g[i]);
    }

    int ans = K;                       // 整段都被修改
    for (int i = 1; i <= n - K; ++i) ans = max(ans, K + f[i]);  // 区间贴右边界
    for (int i = K + 1; i <= n; ++i) ans = max(ans, K + g[i]);  // 区间贴左边界

    bit.init(M);
    for (int k = 1; k <= n; ++k) {
        int j = k - K - 1;             // 允许作为左段末元素的最大下标
        if (j >= 1) bit.upd(rk[j], f[j]);
        int left = bit.qry(rk[k]);      // A[j] <= A[k] 的最优 f[j]
        if (left > 0) ans = max(ans, left + K + g[k]);
    }
    printf("%d\n", ans);
    return 0;
}
