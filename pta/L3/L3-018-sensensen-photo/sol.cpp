#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    if (!(cin >> N >> M)) return 0;

    vector<vector<double>> g(N, vector<double>(M));
    for (int y = 0; y < N; ++y)
        for (int x = 0; x < M; ++x)
            cin >> g[y][x];

    int x1, y1, x2, y2;
    cin >> x1 >> y1 >> x2 >> y2;

    const double SQRT2M1 = sqrt(2.0) - 1.0;
    const double INF = 1e100;

    const int dx[8] = {1, -1, 0, 0, 1, 1, -1, -1};
    const int dy[8] = {0, 0, 1, -1, 1, -1, 1, -1};

    auto cross = [&](int x, int y) -> long long {
        long long vx = x2 - x1, vy = y2 - y1;
        long long wx = x - x1, wy = y - y1;
        return vx * wy - vy * wx;
    };

    auto dijkstra = [&](int side) -> double {
        vector<vector<double>> dist(N, vector<double>(M, INF));
        priority_queue<pair<double, pair<int,int>>,
                       vector<pair<double, pair<int,int>>>,
                       greater<pair<double, pair<int,int>>>> pq;

        dist[y1][x1] = g[y1][x1];
        pq.push({dist[y1][x1], {x1, y1}});

        while (!pq.empty()) {
            auto [d, p] = pq.top();
            pq.pop();
            int x = p.first, y = p.second;
            if (d != dist[y][x]) continue;

            for (int k = 0; k < 8; ++k) {
                int nx = x + dx[k];
                int ny = y + dy[k];

                if (nx < 0 || nx >= M || ny < 0 || ny >= N) continue;

                bool isEnd = (nx == x2 && ny == y2);
                if (!isEnd) {
                    long long cr = cross(nx, ny);
                    if (cr == 0) continue;
                    if ((side == 1 && cr < 0) || (side == -1 && cr > 0)) continue;
                }

                double nd = d + g[ny][nx];
                if (k >= 4) {
                    nd += (g[y][x] + g[ny][nx]) * SQRT2M1;
                }

                if (nd < dist[ny][nx]) {
                    dist[ny][nx] = nd;
                    pq.push({nd, {nx, ny}});
                }
            }
        }

        return dist[y2][x2];
    };

    double ans = dijkstra(1) + dijkstra(-1) - g[y1][x1] - g[y2][x2];
    cout << fixed << setprecision(2) << ans << '\n';
    return 0;
}
