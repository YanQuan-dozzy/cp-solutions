#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

const long long INF = 1e18;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, s, d;
    cin >> n >> m >> s >> d;

    vector<int> teams(n);
    for (int i = 0; i < n; ++i) {
        cin >> teams[i];
    }

    vector<vector<pair<int, int>>> graph(n);
    for (int i = 0; i < m; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        graph[u].push_back({v, w});
        graph[v].push_back({u, w});
    }

    vector<long long> dist(n, INF);
    vector<long long> ways(n, 0);
    vector<int> teamSum(n, 0);
    vector<int> pre(n, -1);

    priority_queue<pair<long long, int>,
                   vector<pair<long long, int>>,
                   greater<pair<long long, int>>> pq;

    dist[s] = 0;
    ways[s] = 1;
    teamSum[s] = teams[s];
    pq.push({0, s});

    while (!pq.empty()) {
        auto [curDist, u] = pq.top();
        pq.pop();

        if (curDist != dist[u]) continue;

        for (auto [v, w] : graph[u]) {
            long long newDist = curDist + w;

            if (newDist < dist[v]) {
                dist[v] = newDist;
                ways[v] = ways[u];
                teamSum[v] = teamSum[u] + teams[v];
                pre[v] = u;
                pq.push({newDist, v});
            } else if (newDist == dist[v]) {
                // 最短路径条数累加
                ways[v] += ways[u];

                // 同样是最短路时，选择救援队更多的方案
                if (teamSum[u] + teams[v] > teamSum[v]) {
                    teamSum[v] = teamSum[u] + teams[v];
                    pre[v] = u;
                }
            }
        }
    }

    cout << ways[d] << ' ' << teamSum[d] << '\n';

    // 还原从 s 到 d 的路径
    vector<int> path;
    for (int cur = d; cur != -1; cur = pre[cur]) {
        path.push_back(cur);
    }
    reverse(path.begin(), path.end());

    for (int i = 0; i < (int)path.size(); ++i) {
        if (i > 0) cout << ' ';
        cout << path[i];
    }
    cout << '\n';

    return 0;
}
