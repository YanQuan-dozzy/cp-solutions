// 蓝桥杯 2024 省赛 C/C++ C 组 · G · 挖矿
//
// 题意：数轴上有 n 个矿洞（坐标可重复），从 0 出发，总移动距离不超过 m，求最多挖到多少矿石。
// 做法：走过的区域一定是一个包含 0 的区间 [-l, r]（挖矿不花额外代价）。
//       先到近的一侧再折返去远的一侧，代价 = 2·min(l,r) + max(l,r)。
//       枚举较短一侧的距离 t（0..m/2），则较长一侧可达 m-2t，两种左右分配各查一次
//       区间内矿洞数（坐标前缀和）。注意 0 处的矿洞在起点就算挖到。
// 复杂度：O(m + n)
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
