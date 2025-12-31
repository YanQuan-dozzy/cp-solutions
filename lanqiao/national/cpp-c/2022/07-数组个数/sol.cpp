// 蓝桥杯 2022 国赛 C/C++ C 组 · G · 数组个数
// 题意：环形数组 A 经一次相邻最大化 b_i=max(a_{i-1},a_i,a_{i+1}) 得到 B，求可行的非负整数 A 个数（模 1e9+7）。
// 做法：环形 DP。a_i 取值不超过 min(b_{i-1},b_i,b_{i+1})；dp[i][j][c0][c1][z] 记录方案数，
//       状态位分别表示 b_i 是否已被 a_{i-1},a_i 满足、b_0 是否已被 a_0,a_1 满足、a_0 的取值 z。
//       首尾在收尾时按环形条件补齐。复杂度 O(n · 11^3)。
#include <bits/stdc++.h>
using namespace std;

const int N = 1010;
const int MOD = 1000000007;
int n;
int dp[N][11][2][2][11], b[N], am[N];

inline int nxt(int idx) { return (idx + 1) % n; }
inline int pre(int idx) { return (idx - 1 + n) % n; }
inline int m(int x) { return x < MOD ? x : x - MOD; }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 0; i < n; ++i) cin >> b[i];
    for (int i = 0; i < n; ++i)
        am[i] = min(b[pre(i)], min(b[i], b[nxt(i)]));

    for (int i = 0; i <= am[0]; ++i)
        if (i < b[0]) dp[0][i][0][0][i] = 1;
        else dp[0][i][1][1][i] = 1;

    for (int x = 0; x <= am[0]; ++x)
        for (int st = 0; st <= 1; ++st)
            for (int j = 0; j <= am[1]; ++j) {
                if (j < b[1] && x < b[1]) {
                    if (j < b[0])
                        dp[1][j][0][st][x] = m(dp[1][j][0][st][x] +
                            m(dp[0][x][0][st][x] + dp[0][x][1][st][x]));
                    else
                        dp[1][j][0][1][x] = m(dp[1][j][0][1][x] +
                            m(dp[0][x][0][st][x] + dp[0][x][1][st][x]));
                } else {
                    if (j < b[0])
                        dp[1][j][1][st][x] = m(dp[1][j][1][st][x] +
                            m(dp[0][x][0][st][x] + dp[0][x][1][st][x]));
                    else
                        dp[1][j][1][1][x] = m(dp[1][j][1][1][x] +
                            m(dp[0][x][0][st][x] + dp[0][x][1][st][x]));
                }
            }

    for (int i = 2; i < n; ++i) {
        int p = i - 1;
        for (int x = 0; x <= am[0]; ++x)
            for (int st = 0; st <= 1; ++st)
                for (int j = 0; j <= am[i]; ++j)
                    for (int z = 0; z <= am[p]; ++z) {
                        if (j < b[i] && z < b[i]) {
                            if (j < b[p]) dp[i][j][0][st][x] += dp[p][z][1][st][x];
                            else dp[i][j][0][st][x] = m(dp[i][j][0][st][x] +
                                m(dp[p][z][0][st][x] + dp[p][z][1][st][x]));
                        } else {
                            if (j < b[p]) dp[i][j][1][st][x] += dp[p][z][1][st][x];
                            else dp[i][j][1][st][x] = m(dp[i][j][1][st][x] +
                                m(dp[p][z][0][st][x] + dp[p][z][1][st][x]));
                        }
                        dp[i][j][0][st][x] %= MOD;
                        dp[i][j][1][st][x] %= MOD;
                    }
    }

    int ans = 0;
    for (int x = 0; x <= am[0]; ++x)
        for (int i = 0; i <= am[n - 1]; ++i) {
            ans = m(ans + dp[n - 1][i][1][1][x]);
            if (i >= b[0]) ans = m(ans + dp[n - 1][i][1][0][x]);
            if (x >= b[n - 1]) ans = m(ans + dp[n - 1][i][0][1][x]);
        }
    cout << ans << "\n";
    return 0;
}
