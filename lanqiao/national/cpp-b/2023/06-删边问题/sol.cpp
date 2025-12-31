// 蓝桥杯 2023 国赛 C/C++ B 组 · F · 删边问题
// 编程：无向图（允许重边）中删一条边，若原图恰好分成 2 个连通分量则合法，
//       求两分量点权和之差的最小值；无合法方案输出 -1。
// 做法：Tarjan 求桥（按边编号去重父边，重边不会被误判为桥），DFS 维护子树点权和；
//       桥 u-v（v 为子结点）切开后一侧权和为 sub[v]，差值 |total - 2*sub[v]|，取最小。
// 复杂度 O(N+M)；点权和用 long long。
#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<long long> w, sub;
vector<vector<pair<int, int>>> g;  // (邻点, 边编号)
vector<int> dfn, low;
int timer = 0;
long long total = 0, ans = LLONG_MAX;
int comp = 0;

void tarjan(int u, int parentEdge) {
    dfn[u] = low[u] = ++timer;
    sub[u] = w[u];
    for (auto [v, eid] : g[u]) {
        if (eid == parentEdge) continue;  // 按边编号跳过父边，重边保留
        if (dfn[v] == 0) {
            tarjan(v, eid);
            low[u] = min(low[u], low[v]);
            sub[u] += sub[v];
            if (dfn[u] < low[v]) {  // 桥
                long long diff = llabs(total - 2 * sub[v]);
                ans = min(ans, diff);
            }
        } else {
            low[u] = min(low[u], dfn[v]);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    w.assign(n + 1, 0);
    sub.assign(n + 1, 0);
    g.assign(n + 1, {});
    dfn.assign(n + 1, 0);
    low.assign(n + 1, 0);

    for (int i = 1; i <= n; ++i) {
        cin >> w[i];
        total += w[i];
    }
    for (int e = 1; e <= m; ++e) {
        int u, v;
        cin >> u >> v;
        g[u].push_back({v, e});
        g[v].push_back({u, e});
    }

    for (int i = 1; i <= n; ++i) {
        if (dfn[i] == 0) {
            ++comp;
            tarjan(i, 0);
        }
    }

    // 原图不连通时，删一条边只会让分量数 +1，不可能恰好为 2 个
    if (comp > 1 || ans == LLONG_MAX) {
        cout << -1 << "\n";
    } else {
        cout << ans << "\n";
    }
    return 0;
}
