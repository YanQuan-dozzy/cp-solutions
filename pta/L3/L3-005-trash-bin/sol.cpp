#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int N, M, K, DS;
    if (scanf("%d %d %d %d", &N, &M, &K, &DS) != 4) return 0;
    int V = N + M;
    vector<vector<pair<int,int>>> adj(V + 1);
    auto parse = [&](const char* s) -> int {
        if (s[0] == 'G') return N + atoi(s + 1);
        return atoi(s);
    };
    char s1[16], s2[16];
    for (int i = 0; i < K; ++i) {
        int d;
        scanf("%s %s %d", s1, s2, &d);
        int u = parse(s1), v = parse(s2);
        adj[u].push_back({v, d});
        adj[v].push_back({u, d});
    }

    const ll INF = (ll)4e18;
    int bestIdx = -1;
    ll bestMin = -1, bestSum = 0;

    for (int g = 1; g <= M; ++g) {
        int src = N + g;
        vector<ll> dist(V + 1, INF);
        priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<>> pq;
        dist[src] = 0;
        pq.push({0, src});
        while (!pq.empty()) {
            auto [d, u] = pq.top(); pq.pop();
            if (d != dist[u]) continue;
            for (auto& e : adj[u]) {
                ll nd = d + e.second;
                if (nd < dist[e.first]) { dist[e.first] = nd; pq.push({nd, e.first}); }
            }
        }
        ll mn = INF, sum = 0;
        bool ok = true;
        for (int i = 1; i <= N; ++i) {
            if (dist[i] == INF || dist[i] > DS) { ok = false; break; }
            mn = min(mn, dist[i]);
            sum += dist[i];
        }
        if (!ok) continue;
        if (mn > bestMin || (mn == bestMin && sum < bestSum)) {
            bestMin = mn; bestSum = sum; bestIdx = g;
        }
    }

    if (bestIdx == -1) {
        puts("No Solution");
    } else {
        ll kMin = bestMin * 10;
        ll kAvg = (20 * bestSum + N) / (2LL * N); // 半值向上
        printf("G%d\n%lld.%lld %lld.%lld\n", bestIdx, kMin / 10, kMin % 10, kAvg / 10, kAvg % 10);
    }
    return 0;
}
