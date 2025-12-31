// 蓝桥杯 2023 省赛 C/C++ A 组 · G · 网络稳定性
// 题意：无向带权图（n <= 1e5, m <= 3e5），定义 A 到 B 的通信稳定性 = 所有 A→B 路径的 min 边权中的最大值，
//       q <= 1e5 次询问，不连通输出 -1。
// 做法：最大瓶颈路 = 最大生成树上两点路径上的最小边权。
//       Kruskal 按边权从大到小建最大生成森林（同时用并查集判连通），
//       再对森林做倍增，预处理 up[j][v]（2^j 级祖先）和 mn[j][v]（向上 2^j 步内的最小边权），
//       询问时把两点提到同深度、再一起上跳，沿路取 min。
// 复杂度：O(m log m + (n + q) log n)。
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005, MAXM = 300005, LOG = 18;  // 2^17 > 1e5
int n, m, q;

struct Edge { int u, v, w; };
static Edge e[MAXM];

int par[MAXN];
static int findRoot(int x) {
    while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; }
    return x;
}

static int head[MAXN], nxt[2 * MAXN], to[2 * MAXN], wgt[2 * MAXN], ec;
static void addTreeEdge(int u, int v, int w) {
    to[++ec] = v; wgt[ec] = w; nxt[ec] = head[u]; head[u] = ec;
    to[++ec] = u; wgt[ec] = w; nxt[ec] = head[v]; head[v] = ec;
}

static int depth[MAXN], up[LOG][MAXN], mn[LOG][MAXN];

static inline int readInt() {
    int c = getchar();
    while (c != '-' && (c < '0' || c > '9')) c = getchar();
    int s = 1;
    if (c == '-') { s = -1; c = getchar(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar(); }
    return x * s;
}

int main() {
    n = readInt(); m = readInt(); q = readInt();
    for (int i = 1; i <= m; ++i) { e[i].u = readInt(); e[i].v = readInt(); e[i].w = readInt(); }
    sort(e + 1, e + m + 1, [](const Edge &a, const Edge &b) { return a.w > b.w; });
    for (int i = 1; i <= n; ++i) par[i] = i;
    for (int i = 1; i <= m; ++i) {  // 最大生成森林
        int ru = findRoot(e[i].u), rv = findRoot(e[i].v);
        if (ru == rv) continue;
        par[ru] = rv;
        addTreeEdge(e[i].u, e[i].v, e[i].w);
    }
    // 逐棵生成树 BFS，求深度与倍增表初值
    for (int i = 1; i <= n; ++i) depth[i] = -1;
    vector<int> que;
    que.reserve(n);
    for (int s = 1; s <= n; ++s) {
        if (depth[s] != -1) continue;
        depth[s] = 0;
        up[0][s] = s;
        mn[0][s] = INT_MAX;
        que.clear();
        que.push_back(s);
        for (size_t h = 0; h < que.size(); ++h) {
            int v = que[h];
            for (int k = head[v]; k; k = nxt[k]) {
                int u = to[k];
                if (depth[u] != -1) continue;
                depth[u] = depth[v] + 1;
                up[0][u] = v;
                mn[0][u] = wgt[k];
                que.push_back(u);
            }
        }
    }
    for (int j = 1; j < LOG; ++j)
        for (int v = 1; v <= n; ++v) {
            up[j][v] = up[j - 1][up[j - 1][v]];
            mn[j][v] = min(mn[j - 1][v], mn[j - 1][up[j - 1][v]]);
        }
    for (int i = 0; i < q; ++i) {
        int x = readInt(), y = readInt();
        if (findRoot(x) != findRoot(y)) { puts("-1"); continue; }  // 不同连通块
        int res = INT_MAX;
        if (depth[x] < depth[y]) swap(x, y);
        int d = depth[x] - depth[y];
        for (int j = 0; j < LOG; ++j)
            if ((d >> j) & 1) { res = min(res, mn[j][x]); x = up[j][x]; }
        if (x != y) {
            for (int j = LOG - 1; j >= 0; --j)
                if (up[j][x] != up[j][y]) {
                    res = min(res, min(mn[j][x], mn[j][y]));
                    x = up[j][x];
                    y = up[j][y];
                }
            res = min(res, min(mn[0][x], mn[0][y]));
        }
        printf("%d\n", res);
    }
    return 0;
}
