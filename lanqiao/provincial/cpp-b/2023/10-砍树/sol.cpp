// 蓝桥杯 2023 省赛 C/C++ B 组 J · 砍树
//
// 题意：给出树上 m 个无序点对 (a_i, b_i)，问能否砍断一条边使每对点都不连通；输出编号最大的可行边，无解输出 -1。
// 做法：一条边可行 <=> 它同时在全部 m 条路径上。用树上差分统计「每条边被多少条路径覆盖」：
//   对每个 (a, b)：diff[a]++, diff[b]++, diff[lca] -= 2；子树求和后，边 (v, parent[v]) 的覆盖数就是 diff[v]。
//   覆盖数 == m 的边即为可行边，取编号最大者。复杂度 O((N + m) log N)。
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;
const int LOG = 17;

vector<pair<int, int>> adj[MAXN];   // (邻居, 边编号)
int up[LOG + 1][MAXN], dep[MAXN], inEdge[MAXN];
long long diff_[MAXN];

int lca(int u, int v) {
    if (dep[u] < dep[v]) swap(u, v);
    for (int j = LOG; j >= 0; --j)
        if (dep[u] - (1 << j) >= dep[v]) u = up[j][u];
    if (u == v) return u;
    for (int j = LOG; j >= 0; --j)
        if (up[j][u] != up[j][v]) u = up[j][u], v = up[j][v];
    return up[0][u];
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 1; i < n; ++i) {
        int x, y;
        scanf("%d %d", &x, &y);
        adj[x].push_back({y, i});
        adj[y].push_back({x, i});
    }
    for (int i = 1; i <= n; ++i) up[0][i] = i;
    vector<int> ord;                 // BFS 序：父亲一定排在儿子前面
    ord.reserve(n);
    vector<char> vis(n + 1, 0);
    queue<int> q;
    q.push(1);
    vis[1] = 1;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        ord.push_back(u);
        for (auto [v, id] : adj[u]) {
            if (vis[v]) continue;
            vis[v] = 1;
            dep[v] = dep[u] + 1;
            up[0][v] = u;
            inEdge[v] = id;
            q.push(v);
        }
    }
    for (int j = 1; j <= LOG; ++j)
        for (int i = 1; i <= n; ++i) up[j][i] = up[j - 1][up[j - 1][i]];

    for (int i = 0; i < m; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        int c = lca(a, b);
        ++diff_[a];
        ++diff_[b];
        diff_[c] -= 2;
    }

    int ans = -1;
    for (int idx = n - 1; idx >= 0; --idx) {          // 倒 BFS 序 = 先儿子后父亲
        int u = ord[idx];
        if (u != 1) {
            if (diff_[u] == m) ans = max(ans, inEdge[u]);
            diff_[up[0][u]] += diff_[u];
        }
    }
    printf("%d\n", ans);
    return 0;
}
