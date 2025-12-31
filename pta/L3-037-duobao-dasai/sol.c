#include <stdio.h>
#include <stdlib.h>

/* L3-037 夺宝大赛 —— 大本营反向 BFS + 按时间分桶 */

#define MAXD 102
static int g[MAXD][MAXD];
static int dist_[MAXD][MAXD];
static int qr[MAXD * MAXD], qc[MAXD * MAXD];

int main(void)
{
    int m, n;
    if (scanf("%d %d", &m, &n) != 2) return 0;

    int bx = 0, by = 0;
    for (int i = 1; i <= m; ++i)
        for (int j = 1; j <= n; ++j) {
            scanf("%d", &g[i][j]);
            if (g[i][j] == 2) { by = i; bx = j; }
        }

    for (int i = 0; i <= m + 1; ++i)
        for (int j = 0; j <= n + 1; ++j) dist_[i][j] = -1;

    int head = 0, tail = 0;
    dist_[by][bx] = 0;
    qr[tail] = by; qc[tail] = bx; ++tail;
    static const int dr[4] = {1, -1, 0, 0};
    static const int dc[4] = {0, 0, 1, -1};
    while (head < tail) {
        int r = qr[head], c = qc[head];
        ++head;
        for (int t = 0; t < 4; ++t) {
            int nr = r + dr[t], nc = c + dc[t];
            if (nr < 1 || nr > m || nc < 1 || nc > n) continue;
            if (g[nr][nc] == 0) continue;
            if (dist_[nr][nc] != -1) continue;
            dist_[nr][nc] = dist_[r][c] + 1;
            qr[tail] = nr; qc[tail] = nc; ++tail;
        }
    }

    int k;
    if (scanf("%d", &k) != 1) return 0;

    static int cnt[MAXD * MAXD], sole[MAXD * MAXD];
    int maxT = 0;
    for (int i = 1; i <= k; ++i) {
        int x, y;
        scanf("%d %d", &x, &y);
        int t = -1;
        if (x >= 1 && x <= n && y >= 1 && y <= m) t = dist_[y][x];
        if (t < 0) continue;
        ++cnt[t];
        sole[t] = i;
        if (t > maxT) maxT = t;
    }

    for (int t = 0; t <= maxT; ++t) {
        if (cnt[t] == 1) {
            printf("%d %d\n", sole[t], t);
            return 0;
        }
    }
    printf("No winner.\n");
    return 0;
}
