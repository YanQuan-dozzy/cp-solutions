#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m, n;
    if (!(cin >> m >> n)) return 0;

    vector<vector<int>> g(m + 1, vector<int>(n + 1));
    int bx = 0, by = 0;
    for (int i = 1; i <= m; ++i) {
        for (int j = 1; j <= n; ++j) {
            cin >> g[i][j];
            if (g[i][j] == 2) { by = i; bx = j; }
        }
    }

    // BFS：从大本营出发求每个格子到大本营的最短时间
    vector<vector<int>> dist(m + 1, vector<int>(n + 1, -1));
    queue<pair<int, int>> q;   // {row, col}
    dist[by][bx] = 0;
    q.push({by, bx});
    const int dr[4] = {1, -1, 0, 0};
    const int dc[4] = {0, 0, 1, -1};
    while (!q.empty()) {
        auto [r, c] = q.front(); q.pop();
        for (int t = 0; t < 4; ++t) {
            int nr = r + dr[t], nc = c + dc[t];
            if (nr < 1 || nr > m || nc < 1 || nc > n) continue;
            if (g[nr][nc] == 0) continue;
            if (dist[nr][nc] != -1) continue;
            dist[nr][nc] = dist[r][c] + 1;
            q.push({nr, nc});
        }
    }

    int k;
    cin >> k;

    // 按到达时间分桶
    vector<vector<int>> bucket;   // bucket[t] = 在 t 时刻到达的队伍编号
    int maxT = 0;
    for (int i = 1; i <= k; ++i) {
        int x, y;                 // x = 列, y = 行
        cin >> x >> y;
        int t = -1;
        if (x >= 1 && x <= n && y >= 1 && y <= m) t = dist[y][x];
        if (t < 0) continue;      // 不可达，直接淘汰
        if (t >= (int)bucket.size()) bucket.resize(t + 1);
        bucket[t].push_back(i);
        maxT = max(maxT, t);
    }

    // 按时间从小到大：同一时刻 >=2 支队伍 → 全部火拼出局；只有 1 支 → 获胜
    for (int t = 0; t <= maxT; ++t) {
        if (t < (int)bucket.size()) {
            if (bucket[t].size() == 1) {
                cout << bucket[t][0] << ' ' << t << '\n';
                return 0;
            }
            // size >= 2：全部火拼，继续看下一时刻；size == 0：跳过
        }
    }
    cout << "No winner.\n";
    return 0;
}
