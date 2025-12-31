// 蓝桥杯 2024 国赛 C/C++ A 组 · H · 最强策略家
// 题意：n×n 矩阵，小蓝每回合放 2 个 1；小桥第 k 回合清一个 k×k 子矩阵。双方最优，
// 求全过程中 1 的个数峰值 X。
// 思路：后手第 k 轮只能清除一个 k×k 区域。把棋盘按边长 k 划分，单边块数 q=⌈n/k⌉，
// 共 q² 个 k×k 块；小蓝可把 1 分散到这些块中，使同一 k×k 块难以同时覆盖多个。
// 转折轮 k 满足 k+1 ≤ q²；该条件关于 k 单调，二分求最大满足的 k，峰值即 k+2，
// 最后按棋盘容量 n² 截断。每组 O(log n)，T ≤ 1e5，n ≤ 1e9。
// 注：判定式为启发式推导，已经 n≤4 极小化极大穷举核对一致，n>4 未做严格证明。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        long long n;
        cin >> n;

        long long lo = 1, hi = n + 1;
        while (lo < hi) {
            long long mid = (lo + hi + 1) / 2;
            long long q = (n + mid - 1) / mid;   // ceil(n/mid)
            if (mid + 1 <= q * q) lo = mid;
            else hi = mid - 1;
        }
        long long ans = lo + 2;
        ans = min(ans, n * n);                  // 峰值不可能超过棋盘格子总数
        cout << ans << '\n';
    }
    return 0;
}
