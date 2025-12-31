// 蓝桥杯 2021 省赛 B 组 E · 路径
//
// 题意：2021 个节点（编号 1..2021）。两个节点 a、b 满足 |a-b| <= 21 时连一条无向边，
//   边权为 lcm(a, b)；否则无边。求 1 到 2021 的最短路径长度。
//
// 做法：建图（每个点最多连 42 条边，共约 4.2 万条），跑 Dijkstra。
//   边权 lcm(a,b) = a / gcd(a,b) * b，最大 2021*2020 ≈ 4e6，dist 用 long long。
// 答案：10266837
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll INF = 1e18;

int main() {
    const int N = 2021;
    vector<vector<pair<int, ll>>> g(N + 1);
    for (int a = 1; a <= N; ++a)
        for (int b = a + 1; b <= min(N, a + 21); ++b) {
            ll w = 1LL * a / __gcd(a, b) * b;      // lcm
            g[a].push_back({b, w});
            g[b].push_back({a, w});
        }

    vector<ll> dist(N + 1, INF);
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;
    dist[1] = 0;
    pq.push({0, 1});
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d != dist[u]) continue;
        for (auto [v, w] : g[u])
            if (d + w < dist[v]) { dist[v] = d + w; pq.push({dist[v], v}); }
    }
    printf("%lld\n", dist[N]);
    return 0;
}
