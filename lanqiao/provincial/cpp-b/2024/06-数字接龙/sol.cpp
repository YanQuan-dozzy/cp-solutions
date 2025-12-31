// 蓝桥杯 2024 省赛 C/C++ B 组 · F · 数字接龙
//
// 题意：N×N（N ≤ 10）棋盘，每格一个 0..K-1 的数。从 (0,0) 出发走八连通的哈密顿路径到
//       (N-1,N-1)，路径上数字须为 0,1,…,K-1,0,1,…，路线不许交叉，求字典序最小的方向串。
// 做法：按方向 0..7 的顺序 DFS 回溯（第一个走通的解即字典序最小），用两张表记录
//       每个 2×2 小方格的 "\"、"/" 对角线是否已被走过，来判"线路交叉"。
//       剪枝：① 当前步之后，未访问格必须从当前位置 8 连通可达；
//             ② 未访问格（终点 (N-1,N-1) 除外）在"未访问 ∪ {当前}"里的可用邻居须 ≥ 2，
//                否则它只能当路径端点，而端点已被"起点侧"和终点占用。
// 复杂度：指数级，但上述剪枝后 N=10 也能秒出。
#include <bits/stdc++.h>
using namespace std;

int N, K, total;
int val[10][10];
bool vis[10][10];
bool diagA[10][10];   // 小方格 (r,c) 的 "\"：(r,c)-(r+1,c+1)
bool diagB[10][10];   // 小方格 (r,c) 的 "/"：(r,c+1)-(r+1,c)
// 方向编号（与题面图一致）：0 上 1 右上 2 右 3 右下 4 下 5 左下 6 左 7 左上
const int DX[8] = {-1, -1, 0, 1, 1, 1, 0, -1};
const int DY[8] = {0, 1, 1, 1, 0, -1, -1, -1};

string ans;

bool prune(int x, int y, int visitedCnt) {
    int rem = total - visitedCnt;
    if (rem == 0) return true;

    static bool seen[10][10];
    memset(seen, 0, sizeof(seen));
    int st[128][2], top = 0;
    seen[x][y] = true;
    st[top][0] = x; st[top][1] = y; top++;
    int cnt = 0;
    while (top) {                              // ① 连通性
        --top;
        int cx = st[top][0], cy = st[top][1];
        for (int d = 0; d < 8; d++) {
            int nx = cx + DX[d], ny = cy + DY[d];
            if (nx < 0 || nx >= N || ny < 0 || ny >= N) continue;
            if (vis[nx][ny] || seen[nx][ny]) continue;
            seen[nx][ny] = true; cnt++;
            st[top][0] = nx; st[top][1] = ny; top++;
        }
    }
    if (cnt != rem) return false;

    for (int i = 0; i < N; i++)                // ② 可用度
        for (int j = 0; j < N; j++) {
            if (vis[i][j]) continue;
            bool isEnd = (i == N - 1 && j == N - 1);
            int deg = 0;
            for (int d = 0; d < 8; d++) {
                int nx = i + DX[d], ny = j + DY[d];
                if (nx < 0 || nx >= N || ny < 0 || ny >= N) continue;
                if (!vis[nx][ny] || (nx == x && ny == y)) deg++;
            }
            if (isEnd) { if (deg == 0) return false; }
            else if (deg < 2) return false;
        }
    return true;
}

bool dfs(int x, int y, int step) {             // step：当前格在路径中的序号（0 起）
    if (step == total - 1) return true;
    int nv = (step + 1) % K;                   // 下一格要求的数值
    for (int d = 0; d < 8; d++) {
        int nx = x + DX[d], ny = y + DY[d];
        if (nx < 0 || nx >= N || ny < 0 || ny >= N) continue;
        if (vis[nx][ny] || val[nx][ny] != nv) continue;

        bool hasDiag = false, isA = true;
        int sr = -1, sc = -1;                  // 所在小方格的左上角
        if (d == 3)      { sr = x;     sc = y;     hasDiag = true; isA = true;  }
        else if (d == 7) { sr = x - 1; sc = y - 1; hasDiag = true; isA = true;  }
        else if (d == 1) { sr = x - 1; sc = y;     hasDiag = true; isA = false; }
        else if (d == 5) { sr = x;     sc = y - 1; hasDiag = true; isA = false; }
        if (hasDiag) {                         // 同一个小方格里另一条对角线已用 → 交叉
            if (isA ? diagB[sr][sc] : diagA[sr][sc]) continue;
        }

        vis[nx][ny] = true;
        if (hasDiag) { if (isA) diagA[sr][sc] = true; else diagB[sr][sc] = true; }
        ans.push_back(char('0' + d));

        int nc = step + 2;
        if (nc == total || (prune(nx, ny, nc) && dfs(nx, ny, step + 1))) return true;

        ans.pop_back();
        if (hasDiag) { if (isA) diagA[sr][sc] = false; else diagB[sr][sc] = false; }
        vis[nx][ny] = false;
    }
    return false;
}

int main() {
    if (scanf("%d %d", &N, &K) != 2) return 0;
    total = N * N;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) scanf("%d", &val[i][j]);

    if (val[0][0] != 0) { puts("-1"); return 0; }
    if (total == 1) { puts(""); return 0; }

    vis[0][0] = true;
    if (dfs(0, 0, 0)) printf("%s\n", ans.c_str());
    else puts("-1");
    return 0;
}
