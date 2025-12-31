// 蓝桥杯 2024 省赛 研究生组 · E · 挖矿
//
// 题意：数轴上 n 个矿洞，从 0 出发每走 1 格可挖掉经过的矿洞，总移动距离不超过 m，
//       求最多挖到多少矿石。（与 2024 省赛 C 组 G 题同题）
// 做法：走过的区域一定是包含 0 的区间 [-l, r]，代价 = 2*min(l,r) + max(l,r)。
//       枚举较短一侧距离 t（0..m/2），较长一侧可达 m-2t，两种左右分配各查一次区间和。
// 复杂度：O(n + m)
#include <bits/stdc++.h>
using namespace std;

const int LIM = 1000000;
const int SZ = 2 * LIM + 1;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<int> cnt(SZ, 0);
    for (int i = 0; i < n; ++i) {
        int x;
        scanf("%d", &x);
        if (x < -LIM) x = -LIM;
        if (x > LIM) x = LIM;
        ++cnt[x + LIM];
    }
    vector<int> pre(SZ + 1, 0);
    for (int i = 0; i < SZ; ++i) pre[i + 1] = pre[i] + cnt[i];

    auto query = [&](long long l, long long r) -> long long {
        if (l < -LIM) l = -LIM;
        if (r > LIM) r = LIM;
        if (l > r) return 0;
        return pre[r + LIM + 1] - pre[l + LIM];
    };

    long long best = 0;
    for (int t = 0; 2 * t <= m; ++t) {
        long long longer = m - 2LL * t;
        best = max(best, max(query(-t, longer), query(-longer, t)));
    }
    printf("%lld\n", best);
    return 0;
}
