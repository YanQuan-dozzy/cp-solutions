// 蓝桥杯 2020 省赛 B 组（第一场）H · 走方格
//
// 题意：n 行 m 列的点阵，从 (1,1) 走到 (n,m)，只能向右或向下。
//   行号与列号都是偶数的格子不能进入。求方案数。
//
// 做法：基础网格 DP。dp[i][j] = dp[i-1][j] + dp[i][j-1]，(i,j) 同为偶数时置 0。
//   n, m <= 30，最大方案数 C(58,29) ≈ 3e16，必须用 long long。
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    static long long dp[35][35];
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j) {
            if (i % 2 == 0 && j % 2 == 0) { dp[i][j] = 0; continue; }   // 禁入格
            if (i == 1 && j == 1) { dp[i][j] = 1; continue; }
            dp[i][j] = dp[i - 1][j] + dp[i][j - 1];
        }
    printf("%lld\n", dp[n][m]);
    return 0;
}
