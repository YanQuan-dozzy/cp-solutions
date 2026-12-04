#include <bits/stdc++.h>
using namespace std;

// 数字三角形：路径和最大，且向左下与向右下的步数相差不超过 1
// dp[i][j] 为走到第 i 行第 j 列的最大和；n 行共走 n-1 步，
// 终点列 j 对应左下 j-1 步、右下 n-j 步，只有 |(j-1)-(n-j)| <= 1 的列合法
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vector<int>> a(n + 1, vector<int>(n + 2, 0)), dp(n + 1, vector<int>(n + 2, INT_MIN));
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= i; ++j) cin >> a[i][j];
    dp[1][1] = a[1][1];
    for (int i = 2; i <= n; ++i)
        for (int j = 1; j <= i; ++j) {
            int best = INT_MIN;
            if (j - 1 >= 1 && dp[i - 1][j - 1] != INT_MIN) best = max(best, dp[i - 1][j - 1]);
            if (j <= i - 1 && dp[i - 1][j] != INT_MIN) best = max(best, dp[i - 1][j]);
            if (best != INT_MIN) dp[i][j] = best + a[i][j];
        }
    int ans = INT_MIN;
    for (int j = 1; j <= n; ++j)
        if (abs((j - 1) - (n - j)) <= 1) ans = max(ans, dp[n][j]);
    cout << ans << '\n';
    return 0;
}
