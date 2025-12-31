// 蓝桥杯 2020 国赛 C/C++ C 组 · H · 补给
// 做法：先在“单次飞行距离 ≤ D”的图上跑 Floyd，求任意两村庄间可中途补油的最短代价；
//       再在该距离矩阵上做状压 TSP，dp[mask][u] 表示已访问 mask、当前停在 u 的最小代价，最后回总部。
// 复杂度：Floyd O(n^3) + 状压 O(n^2 2^n)，n≤20。
#include <bits/stdc++.h>
using namespace std;

const double INF = 1e100;
int n;
double D, x[25], y[25];
double dm[25][25];
double dp[1 << 19][20];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> D;
    for (int i = 1; i <= n; ++i) cin >> x[i] >> y[i];

    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            double dx = x[i] - x[j], dy = y[i] - y[j];
            double d = sqrt(dx * dx + dy * dy);
            dm[i][j] = (d <= D) ? d : INF;
        }
        dm[i][i] = 0.0;
    }
    // Floyd：途中可经其他村庄补油，折叠出最短可达代价
    for (int k = 1; k <= n; ++k)
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j)
                if (dm[i][k] + dm[k][j] < dm[i][j])
                    dm[i][j] = dm[i][k] + dm[k][j];

    int full = 1 << (n - 1);
    for (int mask = 0; mask < full; ++mask)
        for (int i = 1; i <= n; ++i) dp[mask][i] = INF;
    dp[0][1] = 0.0;

    for (int mask = 0; mask < full; ++mask) {
        for (int u = 1; u <= n; ++u) {
            if (dp[mask][u] >= INF / 2) continue;
            for (int v = 2; v <= n; ++v) {
                if (mask & (1 << (v - 2))) continue;
                if (dm[u][v] >= INF / 2) continue;
                int nm = mask | (1 << (v - 2));
                dp[nm][v] = min(dp[nm][v], dp[mask][u] + dm[u][v]);
            }
        }
    }

    double ans = INF;
    int all = full - 1;
    for (int u = 1; u <= n; ++u)
        if (dp[all][u] < INF / 2 && dm[u][1] < INF / 2)
            ans = min(ans, dp[all][u] + dm[u][1]);
    cout << fixed << setprecision(2) << ans << "\n";
    return 0;
}
