// 蓝桥杯 2026 省赛 C/C++ B 组 · F · 应急布线
//
// 题意：N 台机器、M 条残存网线，用并查集得到 c 个连通块（大小 s_1..s_c）。先求让全网连通的最少应急
//       跳线数，再在这一最少数量下，最小化「接入跳线数最多的那台机器」的跳线数。
// 做法：最少跳线 = c - 1（把连通块连成一棵树）。设每个连通块 i 上挂 d_i 条跳线端点，
//       则要 d_i >= 1、sum d_i = 2(c-1)（任一满足这两条的度数序列都能实现成树）。
//       若每台机器最多接 X 条，则连通块 i 至多吸收 s_i * X 个端点（也要不超过树的度数上限 c-1），
//       于是可行性判据是 sum_i min(s_i * X, c - 1) >= 2(c - 1)；它对 X 单调，二分最小 X 即可。
// 复杂度：O((N + M) α(N) + c log c)。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int MAXN = 100005;
int fa[MAXN], sz[MAXN];

int find(int x) { return fa[x] == x ? x : fa[x] = find(fa[x]); }

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 1; i <= n; ++i) {
        fa[i] = i;
        sz[i] = 1;
    }
    for (int i = 0; i < m; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        int ra = find(a), rb = find(b);
        if (ra != rb) {
            fa[ra] = rb;
            sz[rb] += sz[ra];
        }
    }
    vector<ll> s;  // 各连通块的大小
    for (int i = 1; i <= n; ++i)
        if (find(i) == i) s.push_back(sz[i]);
    int c = (int)s.size();
    ll need = c - 1;  // 最少跳线数
    if (c == 1) {
        printf("0 0\n");
        return 0;
    }
    ll total = 2LL * (c - 1);  // 跳线端点总数
    // 二分最小的 X：sum min(s_i * X, c-1) >= total
    ll lo = 1, hi = c - 1;
    while (lo < hi) {
        ll mid = lo + (hi - lo) / 2;
        ll cap = 0;
        for (ll v : s) {
            cap += min(v * mid, (ll)(c - 1));
            if (cap >= total) break;
        }
        if (cap >= total)
            hi = mid;
        else
            lo = mid + 1;
    }
    printf("%lld %lld\n", need, lo);
    return 0;
}
