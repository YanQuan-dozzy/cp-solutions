// 蓝桥杯 2020 省赛 B 组（第一场）J · 网络分析
//
// 题意：n 个节点初始孤立。两种操作：
//   1 a b  连接 a、b（连通分量合并）
//   2 p t  在 p 所在连通分量的每个节点上都累加 t
//   求 m 次操作后每个节点累加到的总信息量。
//
// 做法：带权并查集（差值法）。关键难点是「操作 2 只作用于当时的分量」——
//   如果直接把 t 加到根的标记上，之后合并进来的节点会白白继承这部分信息。
//
//   维护：
//     fa[x]   并查集父指针
//     tag[r]  根 r 所在分量当前的标记值（只在根上有效）
//     d[x]    x 到父节点的「差值补偿」：d[x] = tag[合并时的 x 根] - tag[合并时的 y 根]
//   合并 ra 到 rb 时令 fa[ra] = rb、d[ra] = tag[ra] - tag[rb]，
//   这样 ra 子树里的点累加出的结果仍然是 tag[ra] 而不是 tag[rb]，历史信息不会串。
//
//   find(x) 时沿路径累加 d，最终 ans[x] = tag[root] + d[x]。
//
// 复杂度：近似 O((n + m) α(n))。
#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 10005;
static int fa[MAXN];
static long long tagArr[MAXN], d[MAXN];

static int findRoot(int x) {
    if (fa[x] == x) return x;
    int r = findRoot(fa[x]);
    d[x] += d[fa[x]];            // 递归回来后 fa[x] 已是根
    fa[x] = r;
    return r;
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 1; i <= n; ++i) { fa[i] = i; tagArr[i] = 0; d[i] = 0; }

    for (int op = 0; op < m; ++op) {
        int t, x, y;
        scanf("%d %d %d", &t, &x, &y);
        if (t == 1) {
            int ra = findRoot(x), rb = findRoot(y);
            if (ra == rb) continue;                 // 已连通 / 自环
            fa[ra] = rb;
            d[ra] = tagArr[ra] - tagArr[rb];        // 抵消掉 rb 已有的标记
        } else {
            int r = findRoot(x);
            tagArr[r] += y;                         // 只加到根上，作用于当前分量
        }
    }

    for (int i = 1; i <= n; ++i) {
        int r = findRoot(i);
        long long ans = tagArr[r] + d[i];
        printf("%lld%c", ans, i == n ? '\n' : ' ');
    }
    return 0;
}
