// 蓝桥杯 2023 国赛 C/C++ A 组 · F · 相连的边
// 在树中选 3 条边，使它们连通（端点仅经这三条边即可互相到达），边长和最大。
// 连通的 3 条边只有两种形态：
//   1) 菊花形：3 条边共一个端点 —— 取每个点邻接边权最大的 3 条求和；
//   2) 链形：3 条边依次相连 —— 枚举中间边 (u,v,w)，在 u 侧、v 侧各取一条
//      不与中间边重复的最大邻边，三段相加。
// 每个点只保留最大的两条邻边即可，O(n)，边权和用 64 位整数。
#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int to;
    long long w;
    int id;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<vector<Edge>> adj(n + 1);
    vector<long long> ew(n);
    vector<int> eu(n), ev(n);

    for (int i = 1; i <= n - 1; ++i) {
        int x;
        long long y;
        cin >> x >> y;
        int v = i + 1;  // 第 i 行连接结点 i+1 与 x
        adj[x].push_back({v, y, i});
        adj[v].push_back({x, y, i});
        eu[i] = x;
        ev[i] = v;
        ew[i] = y;
    }

    // 每个点保留权值最大的两条邻边：best1 / best2
    vector<pair<long long, int>> best1(n + 1, {-1, -1});
    vector<pair<long long, int>> best2(n + 1, {-1, -1});

    auto update = [&](int u, long long w, int id) {
        if (w > best1[u].first || (w == best1[u].first && best1[u].second == -1)) {
            best2[u] = best1[u];
            best1[u] = {w, id};
        } else if (w > best2[u].first) {
            best2[u] = {w, id};
        }
    };

    for (int u = 1; u <= n; ++u) {
        for (const auto &e : adj[u]) update(u, e.w, e.id);
    }

    long long ans = 0;

    // 形态 1：菊花形，取每个点最大的 3 条邻边
    for (int u = 1; u <= n; ++u) {
        if (adj[u].size() < 3) continue;
        vector<long long> ws;
        for (const auto &e : adj[u]) ws.push_back(e.w);
        sort(ws.rbegin(), ws.rend());
        ans = max(ans, ws[0] + ws[1] + ws[2]);
    }

    // 形态 2：链形，枚举中间边
    auto bestOther = [&](int u, int excluded) -> long long {
        if (best1[u].second != excluded) return best1[u].first;
        return best2[u].first;
    };

    for (int id = 1; id <= n - 1; ++id) {
        int u = eu[id], v = ev[id];
        long long a = bestOther(u, id);
        long long b = bestOther(v, id);
        if (a >= 0 && b >= 0) {
            ans = max(ans, a + ew[id] + b);
        }
    }

    cout << ans << "\n";
    return 0;
}
