// 蓝桥杯 2025 国赛 研究生组 · O · 巡逻
// 题意：树中统计所有恰好 k 条边的有序路径（正反各算一条）的风险值之和。
// 做法：以每个结点为起点 DFS，深度达到 k 时累加路径边权；有序方向自然被分别统计。
// 复杂度：O(n^2)，n<=5000。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int n, k;
vector<vector<pair<int, ll>>> g;
ll ans = 0;

void dfs(int u, int parent, int depth, ll weight) {
    if (depth == k) { ans += weight; return; }
    for (auto [v, w] : g[u]) {
        if (v == parent) continue;
        dfs(v, u, depth + 1, weight + w);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> k;
    g.assign(n + 1, {});
    for (int i = 1; i < n; ++i) {
        int u, v; ll w;
        cin >> u >> v >> w;
        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }
    for (int s = 1; s <= n; ++s) dfs(s, 0, 0, 0);
    cout << ans << "\n";
    return 0;
}
