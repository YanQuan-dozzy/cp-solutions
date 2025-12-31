#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int u, v;
    long long cost;
};

struct DSU {
    vector<int> parent;

    DSU(int n = 0) { init(n); }

    void init(int n) {
        parent.resize(n + 1);
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] != x) parent[x] = find(parent[x]);
        return parent[x];
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        parent[a] = b;
        return true;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<Edge> edges;
    edges.reserve(M);

    for (int i = 0; i < M; ++i) {
        int u, v, status;
        long long cost;
        cin >> u >> v >> cost >> status;
        if (status == 1) cost = 0;
        edges.push_back({u, v, cost});
    }

    sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) {
        return a.cost < b.cost;
    });

    const long long INF = (long long)4e18;
    long long maxCost = -1;
    vector<int> answer;

    for (int ban = 1; ban <= N; ++ban) {
        DSU dsu(N);
        int need = N - 2;
        int used = 0;
        long long sum = 0;

        if (need > 0) {
            for (const auto& e : edges) {
                if (e.u == ban || e.v == ban) continue;
                if (dsu.unite(e.u, e.v)) {
                    sum += e.cost;
                    ++used;
                    if (used == need) break;
                }
            }
        }

        long long cost = (need <= 0 || used == need) ? sum : INF;

        if (cost > maxCost) {
            maxCost = cost;
            answer.clear();
            answer.push_back(ban);
        } else if (cost == maxCost) {
            answer.push_back(ban);
        }
    }

    if (maxCost == 0) {
        cout << 0 << '\n';
        return 0;
    }

    for (int i = 0; i < (int)answer.size(); ++i) {
        if (i) cout << ' ';
        cout << answer[i];
    }
    cout << '\n';

    return 0;
}
