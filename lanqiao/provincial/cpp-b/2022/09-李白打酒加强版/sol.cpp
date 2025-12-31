// 蓝桥杯 2022 省赛 C/C++ B 组 · I · 李白打酒加强版
//
// 题意：初始 2 斗酒，遇到 N 次店（酒翻倍）、M 次花（喝 1 斗，需有酒），最后一次必须是花且正好喝完，
//   求店/花顺序的方案数（模 1e9+7）。
// 做法：dp[i][j][k] = 用了 i 次店、j 次花、剩 k 斗酒的方案数；转移：店->2k，花->k-1（k>0）。
//   因为最后一次必须是花，答案取 dp[N][M-1][1]（剩 1 斗时再遇一次花恰好喝完）。
//   酒量 > M 的状态永远喝不完，故 k 只需枚举到 M。
// 复杂度：O(N*M*M) 状态数 <= 100*100*100。
#include <bits/stdc++.h>
using namespace std;
const int MOD = 1000000007;

static int dp[105][105][105];  // 8.5 MB，放全局

int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    if (M < 1) { puts("0"); return 0; }

    int lim = max(M, 2);  // 酒量上界：超过 M 斗不可能再喝到 0
    dp[0][0][2] = 1;
    for (int i = 0; i <= N; ++i)
        for (int j = 0; j <= M; ++j)
            for (int k = 0; k <= lim; ++k) {
                int v = dp[i][j][k];
                if (!v) continue;
                if (i < N && 2 * k <= lim) {
                    int &t = dp[i + 1][j][2 * k];
                    t += v;
                    if (t >= MOD) t -= MOD;
                }
                if (j < M && k > 0) {
                    int &t = dp[i][j + 1][k - 1];
                    t += v;
                    if (t >= MOD) t -= MOD;
                }
            }
    printf("%d\n", dp[N][M - 1][1]);
    return 0;
}
