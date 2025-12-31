// 蓝桥杯 2023 国赛 C/C++ A 组 · J · 迷宫探险
// N≤15，状压最短路。状态 (mask, v)：已击杀怪物集合 mask，当前位于 v。
// 两种转移：
//   移动：沿边走到邻点 u，时间 +w，mask、伤害不变；
//   击杀：若 v 未击杀，击杀它，所有仍存活的邻点怪物各攻击一次，
//         伤害 = Σ_{a∈adj(v), a∉mask} atk[a]，时间不变，mask 加入 v。
// 伤害必须始终 < HP（结束时血量 > 0）。Dijkstra 求“击杀全部且到达 N-1”的最小时间，
// 不可行输出 -1。
#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

int N, M, HP;
int atk[15];
vector<pair<int, int>> adj[15];

int dist[1 << 15][15];
int bestDmg[1 << 15][15];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> M >> HP;
    for (int i = 0; i < N; ++i) cin >> atk[i];
    for (int i = 0; i < M; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    int full = (1 << N) - 1;
    for (int mask = 0; mask <= full; ++mask) {
        for (int v = 0; v < N; ++v) {
            dist[mask][v] = INF;
            bestDmg[mask][v] = INF;
        }
    }

    // (时间, mask, v)
    priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>,
                   greater<>> pq;

    dist[0][0] = 0;
    bestDmg[0][0] = 0;
    pq.push({0, 0, 0});

    while (!pq.empty()) {
        auto [t, mask, v] = pq.top();
        pq.pop();
        if (t > dist[mask][v]) continue;
        int dmg = bestDmg[mask][v];

        // 击杀当前点
        if (!(mask & (1 << v))) {
            int add = 0;
            for (auto [u, w] : adj[v]) {
                if (!(mask & (1 << u))) add += atk[u];
            }
            int nd = dmg + add;
            if (nd < HP) {
                int nm = mask | (1 << v);
                if (t < dist[nm][v] || (t == dist[nm][v] && nd < bestDmg[nm][v])) {
                    dist[nm][v] = t;
                    bestDmg[nm][v] = nd;
                    pq.push({t, nm, v});
                }
            }
        }

        // 移动
        for (auto [u, w] : adj[v]) {
            int nt = t + w;
            if (nt < dist[mask][u] ||
                (nt == dist[mask][u] && dmg < bestDmg[mask][u])) {
                dist[mask][u] = nt;
                bestDmg[mask][u] = dmg;
                pq.push({nt, mask, u});
            }
        }
    }

    int ans = dist[full][N - 1];
    cout << (ans == INF ? -1 : ans) << "\n";
    return 0;
}
