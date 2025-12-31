// 蓝桥杯 2023 国赛 C/C++ B 组 · G · AB 路线
// 编程：N×M 迷宫，路线须先连续 K 个 A、再连续 K 个 B、交替进行（最后一段可不满 K 个），
//       求从左上到右下的最少步数；不可达输出 -1。
// 做法：分层 BFS，状态 (x, y, 当前段已走个数 c)；格子字符即当前段类型。
//       同字符：c<K 才能继续，c+1；异字符：仅当 c==K 才可换段，c 重置为 1。
// 复杂度 O(N*M*K)，K<=10。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M, K;
    cin >> N >> M >> K;
    vector<string> g(N);
    for (auto &row : g) cin >> row;

    // dist[x][y][c]：到达该格子且当前段已走 c 个的最少步数，c ∈ [1, K]
    vector<vector<vector<int>>> dist(
        N, vector<vector<int>>(M, vector<int>(K + 1, -1)));

    struct State { int x, y, c; };
    queue<State> q;

    dist[0][0][1] = 0;
    q.push({0, 0, 1});

    const int dx[4] = {1, -1, 0, 0};
    const int dy[4] = {0, 0, 1, -1};

    while (!q.empty()) {
        auto [x, y, c] = q.front();
        q.pop();
        if (x == N - 1 && y == M - 1) {
            cout << dist[x][y][c] << "\n";
            return 0;
        }
        char cur = g[x][y];
        for (int d = 0; d < 4; ++d) {
            int nx = x + dx[d], ny = y + dy[d];
            if (nx < 0 || nx >= N || ny < 0 || ny >= M) continue;
            char nxt = g[nx][ny];
            int nc;
            if (nxt == cur) {
                if (c >= K) continue;       // 本段已满 K 个，必须换字符
                nc = c + 1;
            } else {
                if (c < K) continue;         // 本段未满，不能提前换字符
                nc = 1;
            }
            if (dist[nx][ny][nc] != -1) continue;
            dist[nx][ny][nc] = dist[x][y][c] + 1;
            q.push({nx, ny, nc});
        }
    }

    cout << -1 << "\n";
    return 0;
}
