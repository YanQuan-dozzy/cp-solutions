// 蓝桥杯 2021 省赛 C/C++ A 组 · E · 回路计数（结果填空）
// 题意：21 栋教学楼，a、b 互质时有无向走廊相连。从 1 号楼出发，每栋恰访问一次并回到 1 号楼，
//       求不同的哈密顿回路方案数。
// 做法：状压 DP。固定起点为 1 号，其余 20 点用 0..19 表示（对应原编号 2..21），
//       dp[mask][v] = 已访问集合 mask（不含 1 号）、当前停在 v 的方案数。
//       转移时枚举与 v 互质且未访问的 u；mask 满后所有点都与 1 互质，直接累加进答案。
// 复杂度：O(2^20 * 20 * 20)。答案 881012367360。
#include <bits/stdc++.h>
using namespace std;

int main() {
    const int K = 20;             // 除 1 号楼外的点数（编号 2..21）
    const uint32_t FULL = (1u << K) - 1;
    vector<uint32_t> adj(K, 0);   // 邻接位掩码
    for (int v = 0; v < K; ++v)
        for (int u = 0; u < K; ++u)
            if (gcd(v + 2, u + 2) == 1) adj[v] |= 1u << u;

    // dp[mask * K + v]：已访问集合 mask（第 i 位对应编号 i+2），停在 v 的方案数
    vector<long long> dp((size_t)(1u << K) * K, 0);
    for (int v = 0; v < K; ++v) dp[((size_t)1 << v) * K + v] = 1;  // 1 与所有点互质

    long long ans = 0;
    for (uint32_t mask = 1; mask <= FULL; ++mask) {
        long long *row = &dp[(size_t)mask * K];
        bool full = (mask == FULL);
        for (int v = 0; v < K; ++v) {
            long long cur = row[v];
            if (!cur) continue;
            if (full) {           // 已访问全部点，v 与 1 互质，可以直接回到 1 号楼
                ans += cur;
                continue;
            }
            uint32_t cand = adj[v] & ~mask;
            while (cand) {
                int u = __builtin_ctz(cand);
                cand &= cand - 1;
                dp[(size_t)(mask | (1u << u)) * K + u] += cur;
            }
        }
    }
    cout << ans << '\n';
    return 0;
}
