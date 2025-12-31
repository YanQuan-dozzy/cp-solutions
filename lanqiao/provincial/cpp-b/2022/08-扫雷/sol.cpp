// 蓝桥杯 2022 省赛 C/C++ B 组 · H · 扫雷
//
// 题意：n x m 的 0/1 矩阵，1 表示地雷；输出每个格子：本身是雷输出 9，否则输出周围八格雷的个数。
// 做法：直接对每个格子扫 3x3 邻域累加，边界用条件判断即可。
// 复杂度：O(n*m*9)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    static int g[105][105];
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j) scanf("%d", &g[i][j]);

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (g[i][j] == 1) {
                printf("%d", 9);
            } else {
                int cnt = 0;
                for (int di = -1; di <= 1; ++di)
                    for (int dj = -1; dj <= 1; ++dj) {
                        if (di == 0 && dj == 0) continue;
                        int x = i + di, y = j + dj;
                        if (x >= 0 && x < n && y >= 0 && y < m && g[x][y] == 1) ++cnt;
                    }
                printf("%d", cnt);
            }
            printf(j + 1 == m ? "\n" : " ");
        }
    }
    return 0;
}
