#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    string start, target;
    cin >> N >> K >> start >> target;

    unordered_map<string, int> id;
    vector<string> name;
    vector<int> enemy;

    auto getId = [&](const string& s) -> int {
        auto it = id.find(s);
        if (it != id.end()) return it->second;

        int idx = (int)name.size();
        id[s] = idx;
        name.push_back(s);
        enemy.push_back(0);
        return idx;
    };

    int s = getId(start);

    for (int i = 0; i < N - 1; ++i) {
        string city;
        int e;
        cin >> city >> e;
        int u = getId(city);
        enemy[u] = e;
    }

    int t = getId(target);
    vector<vector<pair<int, int>>> graph(name.size());

    for (int i = 0; i < K; ++i) {
        string a, b;
        int d;
        cin >> a >> b >> d;
        int u = getId(a);
        int v = getId(b);
        graph[u].push_back({v, d});
        graph[v].push_back({u, d});
    }

    int n = (int)name.size();
    const long long INF = (long long)4e18;

    vector<long long> dist(n, INF);
    vector<int> ways(n, 0), towns(n, 0), kill(n, 0), pre(n, -1);

    priority_queue<pair<long long, int>,
                   vector<pair<long long, int>>,
                   greater<pair<long long, int>>> pq;

    dist[s] = 0;
    ways[s] = 1;
    pq.push({0, s});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d != dist[u]) continue;

        for (auto [v, w] : graph[u]) {
            long long nd = d + w;

            if (nd < dist[v]) {
                dist[v] = nd;
                ways[v] = ways[u];
                towns[v] = towns[u] + 1;
                kill[v] = kill[u] + enemy[v];
                pre[v] = u;
                pq.push({nd, v});
            } else if (nd == dist[v]) {
                ways[v] += ways[u];
                int nt = towns[u] + 1;
                int nk = kill[u] + enemy[v];

                if (nt > towns[v] || (nt == towns[v] && nk > kill[v])) {
                    towns[v] = nt;
                    kill[v] = nk;
                    pre[v] = u;
                }
            }
        }
    }

    vector<int> path;
    for (int cur = t; cur != -1; cur = pre[cur]) {
        path.push_back(cur);
    }
    reverse(path.begin(), path.end());

    for (int i = 0; i < (int)path.size(); ++i) {
        if (i) cout << "->";
        cout << name[path[i]];
    }
    cout << '\n';

    cout << ways[t] << ' ' << dist[t] << ' ' << kill[t] << '\n';
    return 0;
}
