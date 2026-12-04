#include <bits/stdc++.h>
using namespace std;

// 作物杂交：把每种作物的"最早获得时间"当最短路距离
// 杂交 a x b -> c 的耗时 = max(获得 a 的时间, 获得 b 的时间) + max(T[a], T[b])
// 用 Dijkstra 松弛：某作物定稿后，去更新以它为亲本的所有杂交方案
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, k, target;
    cin >> n >> m >> k >> target;
    vector<int> grow(n + 1);
    for (int i = 1; i <= n; ++i) cin >> grow[i];

    const long long INF = (long long)4e18;
    vector<long long> dist(n + 1, INF);
    for (int i = 0; i < m; ++i) {
        int seed;
        cin >> seed;
        dist[seed] = 0;       // 已有的种子第一天就能用
    }

    struct Hybrid { int a, b, c; };
    vector<Hybrid> hyb(k);
    vector<vector<int>> byParent(n + 1);   // 以某作物为亲本的杂交编号
    for (int i = 0; i < k; ++i) {
        cin >> hyb[i].a >> hyb[i].b >> hyb[i].c;
        byParent[hyb[i].a].push_back(i);
        byParent[hyb[i].b].push_back(i);
    }

    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
    for (int i = 1; i <= n; ++i)
        if (dist[i] == 0) pq.push({0, i});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d != dist[u]) continue;
        for (int id : byParent[u]) {
            const Hybrid &h = hyb[id];
            int other = (h.a == u ? h.b : h.a);
            if (dist[other] == INF) continue;      // 另一个亲本还没拿到
            long long finish = max(dist[u], dist[other]) + max(grow[h.a], grow[h.b]);
            if (finish < dist[h.c]) {
                dist[h.c] = finish;
                pq.push({finish, h.c});
            }
        }
    }
    cout << dist[target] << '\n';
    return 0;
}
