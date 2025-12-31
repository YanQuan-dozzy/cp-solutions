// 蓝桥杯 2026 国赛 C/C++ A 组 · D · 安全路径
// 题意：树以 1 为根，子树大小为偶数的节点称为平稳基站；求两端之间路径上全是平稳基站的有序路径数。
// 做法：先迭代 DFS 求出每个节点的子树大小，标记平稳节点；再在平稳节点构成的诱导子图中求连通块。
// 一个大小为 s 的连通块贡献 s*(s-1) 条有序路径（x→y 与 y→x 各算一条）。
// 复杂度：O(n)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<vector<int>> g(n + 1);
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    vector<int> parent(n + 1, 0), order;
    order.reserve(n);
    vector<int> stk;
    stk.push_back(1);
    parent[1] = -1;
    while (!stk.empty()) {
        int u = stk.back();
        stk.pop_back();
        order.push_back(u);
        for (int v : g[u]) {
            if (v != parent[u]) {
                parent[v] = u;
                stk.push_back(v);
            }
        }
    }

    vector<int> sz(n + 1, 1);
    for (int i = n - 1; i >= 0; --i) {
        int u = order[i];
        if (parent[u] != -1) sz[parent[u]] += sz[u];
    }

    vector<char> good(n + 1, 0);
    for (int u = 1; u <= n; ++u) good[u] = (sz[u] % 2 == 0);

    vector<char> vis(n + 1, 0);
    long long ans = 0;
    for (int s = 1; s <= n; ++s) {
        if (!good[s] || vis[s]) continue;
        queue<int> q;
        q.push(s);
        vis[s] = 1;
        long long cnt = 0;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            ++cnt;
            for (int v : g[u]) {
                if (good[v] && !vis[v]) {
                    vis[v] = 1;
                    q.push(v);
                }
            }
        }
        ans += cnt * (cnt - 1);
    }

    cout << ans << '\n';
    return 0;
}
