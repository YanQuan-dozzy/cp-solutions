// 蓝桥杯 2023 省赛 C/C++ B 组 F · 岛屿个数
//
// 题意：M x N 的 0/1 地图，1 上下左右连通成岛；被某个岛「环」完全包围的岛算作它的子岛屿、不计数；求岛的个数。
// 做法：把地图四周补一圈 0（外海）。①从 (0,0) 出发按 8 方向 flood fill 海水，标记出与外部连通的海；
//   ②再按 4 方向 flood fill 陆地得到每个岛，只要岛上有格子 4 邻接被标记的「外海」，它就不是子岛屿，计入答案。
//   复杂度 O(MN) 每组。
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 64;
int g[MAXN][MAXN], sea[MAXN][MAXN], vis[MAXN][MAXN];
int M, N;

const int dx8[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
const int dy8[8] = {-1, 0, 1, -1, 1, -1, 0, 1};
const int dx4[4] = {-1, 1, 0, 0};
const int dy4[4] = {0, 0, -1, 1};

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    char row[128];
    while (T--) {
        scanf("%d %d", &M, &N);
        memset(g, 0, sizeof g);
        memset(sea, 0, sizeof sea);
        memset(vis, 0, sizeof vis);
        for (int i = 1; i <= M; ++i) {
            scanf("%s", row);
            for (int j = 1; j <= N; ++j) g[i][j] = row[j - 1] - '0';
        }
        // ① 外海：8 方向 flood fill（海水可以从陆地斜对角缝隙渗过去）
        queue<pair<int, int>> q;
        q.push({0, 0});
        sea[0][0] = 1;
        while (!q.empty()) {
            auto [x, y] = q.front();
            q.pop();
            for (int d = 0; d < 8; ++d) {
                int nx = x + dx8[d], ny = y + dy8[d];
                if (nx < 0 || nx > M + 1 || ny < 0 || ny > N + 1) continue;
                if (sea[nx][ny] || g[nx][ny] == 1) continue;
                sea[nx][ny] = 1;
                q.push({nx, ny});
            }
        }
        // ② 陆地按 4 方向分成岛，统计接触外海的岛
        int ans = 0;
        for (int i = 1; i <= M; ++i)
            for (int j = 1; j <= N; ++j) {
                if (g[i][j] != 1 || vis[i][j]) continue;
                bool outer = false;
                queue<pair<int, int>> lq;
                lq.push({i, j});
                vis[i][j] = 1;
                while (!lq.empty()) {
                    auto [x, y] = lq.front();
                    lq.pop();
                    for (int d = 0; d < 4; ++d) {
                        int nx = x + dx4[d], ny = y + dy4[d];
                        if (nx < 0 || nx > M + 1 || ny < 0 || ny > N + 1) continue;
                        if (sea[nx][ny]) outer = true;            // 该岛紧贴外海
                        if (g[nx][ny] != 1 || vis[nx][ny]) continue;
                        vis[nx][ny] = 1;
                        lq.push({nx, ny});
                    }
                }
                if (outer) ++ans;
            }
        printf("%d\n", ans);
    }
    return 0;
}
