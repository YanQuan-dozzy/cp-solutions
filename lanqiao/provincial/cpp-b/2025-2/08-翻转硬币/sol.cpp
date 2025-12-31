// 蓝桥杯 2025 省赛 第二场 C/C++ B 组 · H · 翻转硬币
//
// 题意：n×m 的 01 矩阵，可以任意翻转整行（可翻多次，等价于选或不选）；每个硬币的价值是
//       它四邻中与它同面的数量之平方，求所有硬币价值之和的最大值。
// 做法：翻转整行不改变「同一行内左右相邻是否同面」，只改变「上下相邻是否同面」：
//       设 s_i 为第 i 行是否翻转，x_i = s_i xor s_{i+1}。若 x_i=0 则第 i、i+1 行之间
//       的同面关系保持原样，若 x_i=1 则全部取反。任意 0/1 序列 x 都可通过选 s 实现
//       （s_1 定下来后逐行推出），所以问题变成对 x 的自由选择。
//       每行硬币的贡献只与 x_{i-1}、x_i 有关，于是按行 DP：
//       dp[i][x] = 前 i 行处理完、且 x_i = x 的最大总价值；转移枚举行的 2×2 种组合。
// 复杂度：O(nm)（每行只多常数 4 倍），空间 O(nm) 存图 / O(1) 存 DP。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int n, m;
vector<string> g;

// 第 r 行的贡献。hasUp/hasDown 表示上/下是否还有相邻行，
// y = x_{r-1}（与上一行的翻转关系），x = x_r（与下一行的翻转关系）。
ll rowValue(int r, bool hasUp, int y, bool hasDown, int x) {
    const string &cur = g[r];
    ll s = 0;
    for (int j = 0; j < m; ++j) {
        int same = 0;                                          // 与原值同面的邻居数
        if (j > 0 && cur[j] == cur[j - 1]) ++same;              // 左右：翻转整行后不变
        if (j + 1 < m && cur[j] == cur[j + 1]) ++same;
        if (hasUp) same += ((g[r - 1][j] == cur[j]) ? 1 : 0) ^ y;    // 上下：受 x 控制
        if (hasDown) same += ((g[r + 1][j] == cur[j]) ? 1 : 0) ^ x;
        s += (ll)same * same;
    }
    return s;
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    g.resize(n);
    char buf[1 << 20];
    for (int i = 0; i < n; ++i) {
        if (scanf("%1048575s", buf) != 1) return 0;
        g[i] = buf;
    }
    if (n == 1) {                                              // 只有一行，横向完全固定
        printf("%lld\n", rowValue(0, false, 0, false, 0));
        return 0;
    }
    ll dp0 = rowValue(0, false, 0, true, 0);                   // x_0 = 0
    ll dp1 = rowValue(0, false, 0, true, 1);                   // x_0 = 1
    for (int i = 1; i + 1 < n; ++i) {
        ll nd0 = max(dp0 + rowValue(i, true, 0, true, 0),
                     dp1 + rowValue(i, true, 1, true, 0));
        ll nd1 = max(dp0 + rowValue(i, true, 0, true, 1),
                     dp1 + rowValue(i, true, 1, true, 1));
        dp0 = nd0;
        dp1 = nd1;
    }
    ll ans = max(dp0 + rowValue(n - 1, true, 0, false, 0),
                 dp1 + rowValue(n - 1, true, 1, false, 0));
    printf("%lld\n", ans);
    return 0;
}
