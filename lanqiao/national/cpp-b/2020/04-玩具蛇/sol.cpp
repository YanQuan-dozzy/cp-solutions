// 蓝桥杯 2020 国赛 C/C++ B 组 · D · 玩具蛇
// 做法：4×4 棋盘上枚举第 1 节的格子，DFS 逐节放到未访问的相邻格，
//       放满 16 节即得到一种标号蛇的摆放方案，累计方案数。
// 复杂度：有向哈密顿路径回溯，状态数很小；答案：552。
#include <bits/stdc++.h>
using namespace std;

bool vis[4][4];
int ans = 0;
const int dx[4] = {-1, 1, 0, 0};
const int dy[4] = {0, 0, -1, 1};

void dfs(int x, int y, int step) {
    if (step == 16) {
        ++ans;
        return;
    }
    for (int d = 0; d < 4; ++d) {
        int nx = x + dx[d], ny = y + dy[d];
        if (nx < 0 || nx >= 4 || ny < 0 || ny >= 4 || vis[nx][ny]) continue;
        vis[nx][ny] = true;
        dfs(nx, ny, step + 1);
        vis[nx][ny] = false;
    }
}

int main() {
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            vis[i][j] = true;
            dfs(i, j, 1);
            vis[i][j] = false;
        }
    }
    cout << ans << "\n";
    return 0;
}
