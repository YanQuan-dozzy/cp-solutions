#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int n;
        cin >> n;

        // 左侧：红色花纹；右侧：蓝色花纹
        vector<vector<int>> adj(n + 1);
        for (int i = 0; i < n; ++i) {
            int r, b;
            cin >> r >> b;
            adj[r].push_back(b);
        }

        const int INF = 1e9;
        vector<int> matchL(n + 1, 0), matchR(n + 1, 0);
        vector<int> dist(n + 1), it(n + 1), chosen(n + 1);
        vector<int> path;
        path.reserve(n + 1);

        int distNil = INF;

        // Hopcroft-Karp 的 BFS 分层
        auto bfs = [&]() -> bool {
            queue<int> q;

            for (int u = 1; u <= n; ++u) {
                if (matchL[u] == 0) {
                    dist[u] = 0;
                    q.push(u);
                } else {
                    dist[u] = INF;
                }
            }

            distNil = INF;

            while (!q.empty()) {
                int u = q.front();
                q.pop();

                if (dist[u] >= distNil) continue;

                for (int v : adj[u]) {
                    int u2 = matchR[v];

                    if (u2 == 0) {
                        distNil = min(distNil, dist[u] + 1);
                    } else if (dist[u2] == INF) {
                        dist[u2] = dist[u] + 1;
                        q.push(u2);
                    }
                }
            }

            return distNil != INF;
        };

        // 迭代版 DFS，避免递归深度过大
        auto dfs = [&](int start) -> bool {
            path.clear();
            path.push_back(start);

            while (!path.empty()) {
                int u = path.back();
                bool pushed = false;

                while (it[u] < (int)adj[u].size()) {
                    int v = adj[u][it[u]++];
                    int u2 = matchR[v];

                    if (u2 == 0) {
                        if (dist[u] + 1 != distNil) continue;

                        chosen[u] = v;

                        for (int x : path) {
                            matchL[x] = chosen[x];
                            matchR[chosen[x]] = x;
                        }

                        return true;
                    }

                    if (dist[u2] == dist[u] + 1) {
                        chosen[u] = v;
                        path.push_back(u2);
                        pushed = true;
                        break;
                    }
                }

                if (!pushed) {
                    dist[u] = INF;
                    path.pop_back();
                }
            }

            return false;
        };

        int matching = 0;

        while (bfs()) {
            fill(it.begin(), it.end(), 0);

            for (int u = 1; u <= n; ++u) {
                if (matchL[u] == 0 && dfs(u)) {
                    ++matching;
                }
            }
        }

        cout << n + matching << '\n';
    }

    return 0;
}
