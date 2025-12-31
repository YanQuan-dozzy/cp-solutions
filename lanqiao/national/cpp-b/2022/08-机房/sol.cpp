// 蓝桥杯 2022 国赛 C/C++ B 组 · H · 机房
// 题意：n 台电脑连成一棵树，节点延迟 = 该节点度数；询问 u→v 唯一路径上所有节点度数之和。
// 做法：树根向 DFS/BFS 求深度、父节点与根路径度数前缀和 S[u]；倍增 LCA。
//       路径和 = S[u]+S[v]-2*S[lca]+deg[lca]（lca 被减两次，补回一次）。
// 复杂度：预处理 O(n log n)，每次询问 O(log n)；n,m≤1e5。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;

    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int x, y;
        cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }

    const int LOG = 17;
    vector<vector<int>> up(LOG, vector<int>(n + 1, 0));
    vector<int> depth(n + 1, 0), S(n + 1, 0), deg(n + 1, 0);

    // 迭代 BFS 求父节点、深度、前缀和
    queue<int> q;
    q.push(1);
    vector<bool> vis(n + 1, false);
    vis[1] = true;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        deg[u] = (int)adj[u].size();
        S[u] = S[up[0][u]] + deg[u];
        for (int v : adj[u]) {
            if (!vis[v]) {
                vis[v] = true;
                up[0][v] = u;
                depth[v] = depth[u] + 1;
                q.push(v);
            }
        }
    }
    for (int k = 1; k < LOG; k++)
        for (int v = 1; v <= n; v++)
            up[k][v] = up[k - 1][up[k - 1][v]];

    auto lca = [&](int u, int v) {
        if (depth[u] < depth[v]) swap(u, v);
        int diff = depth[u] - depth[v];
        for (int k = 0; k < LOG; k++)
            if (diff >> k & 1) u = up[k][u];
        if (u == v) return u;
        for (int k = LOG - 1; k >= 0; k--) {
            if (up[k][u] != up[k][v]) {
                u = up[k][u];
                v = up[k][v];
            }
        }
        return up[0][u];
    };

    while (m--) {
        int u, v;
        cin >> u >> v;
        int l = lca(u, v);
        cout << S[u] + S[v] - 2 * S[l] + deg[l] << "\n";
    }
    return 0;
}
