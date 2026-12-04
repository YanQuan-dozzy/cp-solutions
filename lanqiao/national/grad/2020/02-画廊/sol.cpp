#include <bits/stdc++.h>
using namespace std;

// 画廊：左右两侧各一串画，从起点正中央出发、终点正中央结束，求最短走位。
// 左墙 x = -w/2，右墙 x = +w/2；同侧移动只走 y 方向，换侧要横穿 w
// dp[i][j][0]：已整理左侧前 i 幅、右侧前 j 幅，当前停在左侧第 i 幅
// dp[i][j][1]：同上，当前停在右侧第 j 幅
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int L, R;
    double d, w;
    cin >> L >> R >> d >> w;
    vector<double> u(L + 1), v(R + 1);
    for (int i = 1; i <= L; ++i) cin >> u[i];
    for (int i = 1; i <= R; ++i) cin >> v[i];

    const double INF = 1e18;
    vector<vector<array<double, 2>>> dp(L + 1, vector<array<double, 2>>(R + 1, {INF, INF}));
    auto cross = [&](double dy) { return hypot(w, dy); };          // 换侧
    auto fromCenter = [&](double y) { return hypot(w / 2, y); };   // 起点/终点 -> 某幅画

    if (L) dp[1][0][0] = fromCenter(u[1]);
    if (R) dp[0][1][1] = fromCenter(v[1]);

    for (int i = 0; i <= L; ++i)
        for (int j = 0; j <= R; ++j) {
            double a = dp[i][j][0], b = dp[i][j][1];
            if (a < INF) {
                if (i + 1 <= L) dp[i + 1][j][0] = min(dp[i + 1][j][0], a + fabs(u[i + 1] - u[i]));
                if (j + 1 <= R) dp[i][j + 1][1] = min(dp[i][j + 1][1], a + cross(fabs(u[i] - v[j + 1])));
            }
            if (b < INF) {
                if (j + 1 <= R) dp[i][j + 1][1] = min(dp[i][j + 1][1], b + fabs(v[j + 1] - v[j]));
                if (i + 1 <= L) dp[i + 1][j][0] = min(dp[i + 1][j][0], b + cross(fabs(v[j] - u[i + 1])));
            }
        }

    double ans = INF;
    if (L) ans = min(ans, dp[L][R][0] + fromCenter(fabs(d - u[L])));
    if (R) ans = min(ans, dp[L][R][1] + fromCenter(fabs(d - v[R])));
    cout << fixed << setprecision(2) << ans + 1e-9 << '\n';
    return 0;
}
