// 蓝桥杯 2023 国赛 C/C++ C 组 · G · 走方格
// 题意：N×N 方格，从 (0,0) 到 (N-1,N-1)，可下移/右移 1 秒，也可在同一行沿严格递减
//       序列一次性跳到任意远端，花费 1 秒。求最少秒数。
// 做法：无权最短路 BFS。每个格子扩展下移、右移，以及向左/右的严格递减连续段内所有可达点。
// 复杂度 O(N²) 量级；H ∈ [0,100]，递减连续段长度不超过 101。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<vector<int>> H(N, vector<int>(N));
    for (auto &row : H) for (auto &x : row) cin >> x;

    vector<vector<int>> dist(N, vector<int>(N, -1));
    queue<pair<int, int>> q;
    dist[0][0] = 0;
    q.push({0, 0});

    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();
        int nd = dist[r][c] + 1;

        if (r + 1 < N && dist[r + 1][c] < 0) {
            dist[r + 1][c] = nd;
            q.push({r + 1, c});
        }
        if (c + 1 < N && dist[r][c + 1] < 0) {
            dist[r][c + 1] = nd;
            q.push({r, c + 1});
        }

        // 向右严格递减段跳跃
        for (int k = c + 1; k < N && H[r][k - 1] > H[r][k]; ++k) {
            if (dist[r][k] < 0) {
                dist[r][k] = nd;
                q.push({r, k});
            }
        }
        // 向左严格递减段跳跃
        for (int k = c - 1; k >= 0 && H[r][k + 1] > H[r][k]; --k) {
            if (dist[r][k] < 0) {
                dist[r][k] = nd;
                q.push({r, k});
            }
        }
    }

    cout << dist[N - 1][N - 1] << "\n";
    return 0;
}
