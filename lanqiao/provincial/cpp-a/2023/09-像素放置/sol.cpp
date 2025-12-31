// 蓝桥杯 2023 省赛 C/C++ A 组 · I · 像素放置
// 题意：n, m <= 10 的棋盘，部分格子给了数字 x（0~9），表示它自己 + 周围八格的九个格子里黑格恰有 x 个；
//       求一种填充方案（题目保证有解且唯一），白格输出 0、黑格输出 1。
// 做法：按行优先顺序逐格决定黑/白，回溯搜索。每决定一格，就更新「受它影响的数字格」的已定黑格数 cnt
//       与剩余未定格数 rem，并做两条精确剪枝：cnt > x，或 cnt + rem < x。
//       当某数字格邻域全部定完时（rem == 0），两条剪枝恰好把它夹逼成 cnt == x，因此不必再单独判定。
//       因为解唯一，找到的第一组解就是答案。
// 复杂度：最坏 O(2^(n·m))，但剪枝极强（唯一解 + 每格最多被 9 个约束夹住），实测 10×10 随机棋盘毫秒级。
#include <bits/stdc++.h>
using namespace std;

int n, m;
int need[105];        // 数字格的约束值
int isCon[12][12];    // >=0 表示该格是数字格，值为约束下标
int nbStart[105], nbCnt[105], nbList[105 * 9];  // 每个格子被哪些数字格约束
int cnt[105], rem[105];                          // 各约束已确定的黑格数 / 剩余未定格数
int colr[105];                                   // 每格的取值：-1 未定，0 白，1 黑
int K;                                           // 约束个数

static bool dfs(int k) {
    if (k == n * m) return true;
    int s = nbStart[k], c = nbCnt[k];
    for (int val = 0; val <= 1; ++val) {
        bool ok = true;
        for (int t = 0; t < c; ++t) { int id = nbList[s + t]; cnt[id] += val; --rem[id]; }
        for (int t = 0; t < c; ++t) {  // 两条精确剪枝
            int id = nbList[s + t];
            if (cnt[id] > need[id] || cnt[id] + rem[id] < need[id]) { ok = false; break; }
        }
        if (ok) {
            colr[k] = val;
            if (dfs(k + 1)) return true;
            colr[k] = -1;
        }
        for (int t = 0; t < c; ++t) { int id = nbList[s + t]; cnt[id] -= val; ++rem[id]; }
    }
    return false;
}

int main() {
    if (scanf("%d%d", &n, &m) != 2) return 0;
    K = 0;
    for (int i = 0; i <= n + 1 && i < 12; ++i)
        for (int j = 0; j <= m + 1 && j < 12; ++j) isCon[i][j] = -1;
    for (int i = 0; i < n; ++i) {
        char buf[16];
        scanf("%s", buf);
        for (int j = 0; j < m; ++j)
            if (buf[j] >= '0' && buf[j] <= '9') {
                isCon[i][j] = K;
                need[K] = buf[j] - '0';
                cnt[K] = 0;
                rem[K] = 3 * 3;  // 实际九邻域格数（越界部分会在下面不计）
                ++K;
            }
    }
    // 统计每个数字格的真实邻域格数，并建立「格子 -> 约束」的反向表
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j) {
            int k = i * m + j;
            nbStart[k] = k * 9;
            nbCnt[k] = 0;
            for (int di = -1; di <= 1; ++di)
                for (int dj = -1; dj <= 1; ++dj) {
                    int x = i + di, y = j + dj;
                    if (x < 0 || x >= n || y < 0 || y >= m) continue;
                    if (isCon[x][y] >= 0) nbList[nbStart[k] + nbCnt[k]++] = isCon[x][y];
                }
        }
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            if (isCon[i][j] >= 0) {
                int id = isCon[i][j], c = 0;
                for (int di = -1; di <= 1; ++di)
                    for (int dj = -1; dj <= 1; ++dj) {
                        int x = i + di, y = j + dj;
                        if (x >= 0 && x < n && y >= 0 && y < m) ++c;
                    }
                rem[id] = c;
            }
    for (int k = 0; k < n * m; ++k) colr[k] = -1;

    dfs(0);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) putchar(colr[i * m + j] == 1 ? '1' : '0');
        putchar('\n');
    }
    return 0;
}
