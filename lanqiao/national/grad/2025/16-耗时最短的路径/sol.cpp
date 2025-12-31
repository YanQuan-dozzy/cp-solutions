// 蓝桥杯 2025 国赛 研究生组 · P · 耗时最短的路径（洛谷 P15441）
// 题意：双向边带时间窗 [s,e]，最多 k 次忽略时间窗；1 号结点时刻 0 出发，求到 n 号结点最短耗时，不可达 -1。
// 做法：Dijkstra，状态 (结点, 已用忽略次数)，记录最早到达时刻。
//       普通通过：等待到 max(t,s)，若不晚于 e 则到达时刻 max(t,s)+w；
//       忽略窗口：直接到达 t+w，忽略次数 +1。结点可任意停留。
// 复杂度：O((n+m)k log(nk))。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll INF = 4e18;

struct Edge { int to, w, s, e; };

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;
    vector<vector<Edge>> g(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v, w, s, e;
        cin >> u >> v >> w >> s >> e;
        g[u].push_back({v, w, s, e});
        g[v].push_back({u, w, s, e});
    }

    vector<vector<ll>> dist(n + 1, vector<ll>(k + 1, INF));
    priority_queue<tuple<ll, int, int>, vector<tuple<ll, int, int>>, greater<>> pq;
    dist[1][0] = 0;
    pq.push({0, 1, 0});

    while (!pq.empty()) {
        auto [t, u, used] = pq.top(); pq.pop();
        if (t != dist[u][used]) continue;
        for (const Edge& ed : g[u]) {
            int v = ed.to;
            // 忽略时间窗
            if (used < k) {
                ll nt = t + ed.w;
                if (nt < dist[v][used + 1]) {
                    dist[v][used + 1] = nt;
                    pq.push({nt, v, used + 1});
                }
            }
            // 普通通过，可停留等待到窗口起点
            ll enter = max(t, (ll)ed.s);
            if (enter <= ed.e) {
                ll nt = enter + ed.w;
                if (nt < dist[v][used]) {
                    dist[v][used] = nt;
                    pq.push({nt, v, used});
                }
            }
        }
    }

    ll ans = INF;
    for (int j = 0; j <= k; ++j) ans = min(ans, dist[n][j]);
    cout << (ans == INF ? -1 : ans) << "\n";
    return 0;
}
