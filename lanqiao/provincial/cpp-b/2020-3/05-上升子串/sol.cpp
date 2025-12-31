// 蓝桥杯 2020 省赛 第三场 C/C++ B 组 · E · 上升子串
// 组别：C/C++ A 组 · C/C++ B 组（洛谷 P8721 填空问题 E）
//
// 题意：给定 n 行 m 列的字母矩阵，统计「上升子串」个数：从某格出发，每一步只能走到
//       上下左右相邻且字母严格更大的格子，可以随时停下；起点/路径不同即视为不同子串。
// 做法：严格上升保证无环、路径长度 <= 26。设 f[i][j] 为「从 (i,j) 出发的上升子串数」，
//       则 f[i][j] = 1 + Σ f[邻格]（只累加字母更小的邻格），记忆化搜索即可，答案 = Σ f。
// 复杂度：O(nm)，每个格子只会被计算一次。
//
// 说明：官方数据 inc.txt 未随题面发布（洛谷 P8721 标题也标注「缺少 inc.txt, E 题数据」），
//       所以这里从标准输入读入矩阵：第一行 n m，随后 n 行每行 m 个大写字母。
//       用题面给出的样例矩阵 AB / BC 验证，结果为 10，与题面一致。
#include <bits/stdc++.h>
using namespace std;

static int n, m;
static vector<string> g;
static vector<vector<long long>> f;
static const int dx[4] = {-1, 1, 0, 0}, dy[4] = {0, 0, -1, 1};

static long long dfs(int i, int j) {
    if (f[i][j] >= 0) return f[i][j];
    long long res = 1;                            // 路径只有自己
    for (int d = 0; d < 4; ++d) {
        int x = i + dx[d], y = j + dy[d];
        if (x < 0 || x >= n || y < 0 || y >= m) continue;
        if (g[x][y] < g[i][j]) res += dfs(x, y);  // 只能走向字母更小的邻格
    }
    return f[i][j] = res;
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    g.assign(n, string());
    char buf[8192];
    for (int i = 0; i < n; ++i) {
        scanf("%8191s", buf);
        g[i] = buf;
    }
    f.assign(n, vector<long long>(m, -1));
    long long ans = 0;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j) ans += dfs(i, j);
    printf("%lld\n", ans);
    return 0;
}
