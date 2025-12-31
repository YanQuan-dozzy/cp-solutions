// 蓝桥杯 2021 国赛 C/C++ A 组 · D · 覆盖
// 题意：求 8×8 棋盘用 1×2 多米诺骨牌完全覆盖的方案数（棋盘图案固定，旋转不算同一种）。
// 做法：逐行轮廓线 DP（状态 mask 记录上一行竖放延伸到本行的格子），行内 DFS 决策竖放/横放。
// 答案：12988816（题面给定 2×2=2、4×4=36，本程序同样复现；与轮廓线枚举第二条路径互证）。
#include <bits/stdc++.h>
using namespace std;

const int N = 8;
long long dp[1 << N], nxt[1 << N];

// 填充当前行：col 当前列，mask 上一行落下的占用，down 向下方一行伸出的竖放位
void dfs(int col, int mask, int down, long long ways) {
    if (col == N) {
        nxt[down] += ways;
        return;
    }
    if (mask >> col & 1) {  // 已被上一行竖牌占用
        dfs(col + 1, mask, down, ways);
        return;
    }
    // 竖放：占据本格并向下一行伸一格
    dfs(col + 1, mask, down | (1 << col), ways);
    // 横放：与右侧相邻格同放一张横牌
    if (col + 1 < N && !(mask >> (col + 1) & 1)) {
        dfs(col + 2, mask, down, ways);
    }
}

int main() {
    dp[0] = 1;
    for (int row = 0; row < N; ++row) {
        memset(nxt, 0, sizeof(nxt));
        for (int mask = 0; mask < (1 << N); ++mask) {
            if (dp[mask]) dfs(0, mask, 0, dp[mask]);
        }
        memcpy(dp, nxt, sizeof(dp));
    }
    cout << dp[0] << "\n";
    return 0;
}
