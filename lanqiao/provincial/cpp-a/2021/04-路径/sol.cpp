// 蓝桥杯 2021 省赛 C/C++ A 组 · D · 路径（结果填空）
// 题意：结点 1..2021，|a-b| <= 21 的两点间有长度为 lcm(a,b) 的无向边，求 1 到 2021 的最短路。
// 做法：按定义建图（每个点最多连 42 条边），跑 Dijkstra。
// 复杂度：O(E log V)，E ≈ 2021*21。答案 10266837。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    const int N = 2021;
    const ll INF = LLONG_MAX / 4;
    vector<vector<pair<int, ll>>> g(N + 1);
    for (int a = 1; a <= N; ++a)
        for (int b = a + 1; b <= N && b - a <= 21; ++b) {
            ll w = (ll)a / gcd(a, b) * b;  // lcm
            g[a].push_back({b, w});
            g[b].push_back({a, w});
        }
    vector<ll> d(N + 1, INF);
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;
    d[1] = 0;
    pq.push({0, 1});
    while (!pq.empty()) {
        auto [du, u] = pq.top();
        pq.pop();
        if (du != d[u]) continue;
        if (u == N) break;
        for (auto [v, w] : g[u])
            if (du + w < d[v]) {
                d[v] = du + w;
                pq.push({d[v], v});
            }
    }
    cout << d[N] << '\n';
    return 0;
}
