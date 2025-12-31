// 蓝桥杯 2021 省赛 第二场 C/C++ B 组 · J · 国际象棋
//
// 题意：在 N×M 的棋盘上放 K 个互不攻击的马，求方案数 mod 1e9+7。
// 做法：马只影响相邻两列 —— 同行不同列不冲突；列距 1 时行距 2 冲突，列距 2 时行距 1 冲突。
//   故按列做状压 DP：把行数 N(<=6) 压成掩码，状态 (上两列掩码 m2, 上一列掩码 m1, 已放数 k)，
//   枚举当前列掩码 t 需满足 t 与 m1 行距不为 2、与 m2 行距不为 1。
//   复杂度 O(M · 2^(3N) · K)，N<=6、M<=100、K<=20。
#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000007;
const int MAXS = 1 << 6;

int pc[MAXS];
bool okRow2[MAXS][MAXS];  // 相邻列（列距 1）：不允许行距 2
bool okRow1[MAXS][MAXS];  // 隔一列（列距 2）：不允许行距 1
int dp[MAXS][MAXS][21];   // dp[m2][m1][k]
int ndp[MAXS][MAXS][21];
vector<int> nxt[MAXS][MAXS];

int main() {
    int N, M, K;
    if (scanf("%d %d %d", &N, &M, &K) != 3) return 0;
    int n = min(N, M), m = max(N, M);  // 行列互换，行数取小的
    int full = 1 << n;
    for (int i = 0; i < full; ++i) pc[i] = __builtin_popcount((unsigned)i);

    for (int a = 0; a < full; ++a)
        for (int b = 0; b < full; ++b) {
            bool ok2 = true, ok1 = true;
            for (int i = 0; i < n; ++i) {
                if (!(a >> i & 1)) continue;
                for (int d = -2; d <= 2; d += 4) {
                    int j = i + d;
                    if (j >= 0 && j < n && (b >> j & 1)) ok2 = false;
                }
                for (int d = -1; d <= 1; d += 2) {
                    int j = i + d;
                    if (j >= 0 && j < n && (b >> j & 1)) ok1 = false;
                }
            }
            okRow2[a][b] = ok2;
            okRow1[a][b] = ok1;
        }

    // nxt[m1][m2]：在当前列放 t 的合法掩码集合（t 与上一列 m1、上上列 m2 均不冲突）
    for (int m1 = 0; m1 < full; ++m1)
        for (int m2 = 0; m2 < full; ++m2)
            for (int t = 0; t < full; ++t)
                if (okRow2[t][m1] && okRow1[t][m2]) nxt[m1][m2].push_back(t);

    dp[0][0][0] = 1;
    for (int c = 1; c <= m; ++c) {
        memset(ndp, 0, sizeof(ndp));
        for (int m1 = 0; m1 < full; ++m1)
            for (int m2 = 0; m2 < full; ++m2) {
                const vector<int> &L = nxt[m1][m2];
                for (int k = 0; k <= K; ++k) {
                    int v = dp[m2][m1][k];
                    if (!v) continue;
                    for (int t : L) {
                        int nk = k + pc[t];
                        if (nk > K) continue;
                        int &x = ndp[m1][t][nk];
                        x += v;
                        if (x >= MOD) x -= MOD;
                    }
                }
            }
        memcpy(dp, ndp, sizeof(dp));
    }

    int ans = 0;
    for (int m1 = 0; m1 < full; ++m1)
        for (int m2 = 0; m2 < full; ++m2) {
            ans += dp[m2][m1][K];
            if (ans >= MOD) ans -= MOD;
        }
    printf("%d\n", ans);
    return 0;
}
