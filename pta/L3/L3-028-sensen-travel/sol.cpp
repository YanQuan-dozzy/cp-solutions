#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll INF = (1LL << 62);

struct Edge {
    int to;
    ll w;
};

vector<ll> dijkstra(int s, const vector<vector<Edge>>& g) {
    int n = (int)g.size() - 1;
    vector<ll> dist(n + 1, INF);
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;

    dist[s] = 0;
    pq.push({0, s});

    while (!pq.empty()) {
        auto [du, u] = pq.top();
        pq.pop();

        if (du != dist[u]) continue;

        for (auto &e : g[u]) {
            if (dist[e.to] > du + e.w) {
                dist[e.to] = du + e.w;
                pq.push({dist[e.to], e.to});
            }
        }
    }

    return dist;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q;
    cin >> n >> m >> q;

    vector<vector<Edge>> g(n + 1), rg(n + 1);

    for (int i = 0; i < m; ++i) {
        int u, v;
        ll c, d;
        cin >> u >> v >> c >> d;

        // 正向图：现金费用
        g[u].push_back({v, c});

        // 反向图：旅游金费用
        rg[v].push_back({u, d});
    }

    vector<ll> a(n + 1);
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
    }

    // C[i]：从 1 到 i 的最少现金花费
    vector<ll> C = dijkstra(1, g);

    // D[i]：从 i 到 n 的最少旅游金花费
    vector<ll> D = dijkstra(n, rg);

    vector<ll> val(n + 1, INF);
    set<pair<ll, int>> st;

    auto calc = [&](int i) -> ll {
        if (C[i] >= INF || D[i] >= INF) return INF;
        return C[i] + (D[i] + a[i] - 1) / a[i];
    };

    for (int i = 1; i <= n; ++i) {
        val[i] = calc(i);
        if (val[i] < INF) {
            st.insert({val[i], i});
        }
    }

    while (q--) {
        int x;
        ll newA;
        cin >> x >> newA;

        if (val[x] < INF) {
            st.erase({val[x], x});
        }

        a[x] = newA;
        val[x] = calc(x);

        if (val[x] < INF) {
            st.insert({val[x], x});
        }

        cout << st.begin()->first << '\n';
    }

    return 0;
}
