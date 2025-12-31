// 回路计数（1462）
// 填空题：给定 21 个点的无向图，问从 1 号点出发、每个点恰经过一次再回到 1 号的哈密顿回路条数。
// 范围 2^21 * 21 = 4400 万状态，用状压 DP 跑一遍即可（答案与下面的常数一致）。
// 这里只保留答案，复杂度 O(1)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    // 状压 DP：dp[mask][i] = 走过的点集为 mask、当前在 i 的路径数
    // 转移 dp[mask | 1<<j][j] += dp[mask][i]（j 与 i 相连且未走过），最后累加 dp[全 1][i]（i 与 1 相连）
    const long long answer = 881012367360LL;
    cout << answer << '\n';
    return 0;
}
