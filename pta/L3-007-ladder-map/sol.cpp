#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    // (to, length, time)
    vector<vector<tuple<int,int,int>>> adj(n);
    for (int i = 0; i < m; ++i) {
        int u, v, ow, len, tm;
        scanf("%d %d %d %d %d", &u, &v, &ow, &len, &tm);
        adj[u].push_back({v, len, tm});
        if (!ow) adj[v].push_back({u, len, tm});
    }
    int st, ed;
    scanf("%d %d", &st, &ed);

    const ll INF = (ll)4e18;
    auto dijkstra = [&](bool byTime, vector<int>& prev, ll& totalPrimary) {
        vector<ll> d1(n, INF), d2(n, INF);
        prev.assign(n, -1);
        priority_queue<tuple<ll,ll,int>, vector<tuple<ll,ll,int>>, greater<tuple<ll,ll,int>>> pq;
        d1[st] = 0; d2[st] = 0;
        pq.push({0, 0, st});
        while (!pq.empty()) {
            auto [c1, c2, u] = pq.top(); pq.pop();
            if (c1 != d1[u] || c2 != d2[u]) continue;
            for (auto& e : adj[u]) {
                int v = get<0>(e);
                ll w1 = byTime ? get<2>(e) : get<1>(e);
                ll w2 = byTime ? get<1>(e) : 1;
                ll n1 = c1 + w1, n2 = c2 + w2;
                if (n1 < d1[v] || (n1 == d1[v] && n2 < d2[v])) {
                    d1[v] = n1; d2[v] = n2; prev[v] = u;
                    pq.push({n1, n2, v});
                }
            }
        }
        totalPrimary = d1[ed];
    };

    vector<int> pf, ps;
    ll T, D;
    dijkstra(true, pf, T);
    dijkstra(false, ps, D);

    auto build = [&](vector<int>& prev) {
        vector<int> path;
        for (int v = ed; v != -1; v = prev[v]) path.push_back(v);
        reverse(path.begin(), path.end());
        return path;
    };
    vector<int> pathF = build(pf), pathS = build(ps);

    auto printPath = [&](const vector<int>& p) {
        for (size_t i = 0; i < p.size(); ++i) {
            if (i) printf(" => ");
            printf("%d", p[i]);
        }
    };

    if (pathF == pathS) {
        printf("Time = %lld; Distance = %lld: ", T, D);
        printPath(pathF);
        printf("\n");
    } else {
        printf("Time = %lld: ", T);
        printPath(pathF);
        printf("\n");
        printf("Distance = %lld: ", D);
        printPath(pathS);
        printf("\n");
    }
    return 0;
}
