// 蓝桥杯 2026 国赛 C/C++ B 组 · D · 灯带修补
// 组别：C/C++ B 组
// 洛谷 P16796  https://www.luogu.com.cn/problem/P16796
// 题意：环形灯带 N 颗灯珠，相邻亮度差绝对值大于 K 视为不稳定；先选切口展成一排，
//       再选一段连续灯珠，段内不稳定相邻对数量不超过 M，求最长可展示灯珠数。
// 做法：把数组复制一倍破环为链；将相邻对是否不稳定压缩成 0/1 边序列并做前缀和，
//       对每个起点用二分（upper_bound）找出预算 M 内能延伸到的最远终点，长度不超过 N。
// 复杂度：O(n log n)，n ≤ 2×10^5。
// 注意：实际输入顺序为 N M K（样例与评测一致），题面文字先提 K 后提 M。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    long long k;
    cin >> n >> m >> k;

    vector<long long> a(2 * n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    for (int i = 0; i < n; ++i) a[n + i] = a[i];

    // pre[t] = 前 t 条边（连接第 0..t-1 颗与下一颗灯珠）中不稳定边的数量。
    vector<int> pre(2 * n, 0);
    for (int i = 0; i + 1 < 2 * n; ++i) {
        pre[i + 1] = pre[i] + (llabs(a[i] - a[i + 1]) > k ? 1 : 0);
    }

    int ans = 1;  // 至少可以展示一颗灯珠（段内没有相邻对）。
    for (int l = 0; l < n; ++l) {
        // 边窗口为 e[l .. r-1]，对应灯珠段 [l, r)，不稳定数 = pre[r] - pre[l]。
        int pos = upper_bound(pre.begin() + l, pre.begin() + l + n + 1, pre[l] + m) - pre.begin();
        int len = min(n, pos - l);
        ans = max(ans, len);
    }

    cout << ans << '\n';
    return 0;
}
