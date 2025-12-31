// 蓝桥杯 2020 省赛第二场 C/C++ A 组 A · 平面分割
//
// 题意：20 个圆与 20 条直线最多把平面分成多少个部分。
// 做法：dp[i][j] 表示用了 i 个圆、j 条直线时的最大部分数，转移只取决于「下一个加圆还是加直线」：
//       新曲线与已有图形交出 p 个点，就被切成 p 段（直线是 p+1 段），每段多分出 1 个部分。
//       圆在没有任何交点时（只有 1 个圆）也把平面分成内外两块，故新增量取 max(1, p)。
// 复杂度：O(20^2)，答案 1392。
#include <bits/stdc++.h>
using namespace std;

int main() {
    const int N = 20;
    static int dp[25][25];
    dp[0][0] = 1;  // 空平面算 1 个部分
    for (int i = 0; i <= N; ++i) {
        for (int j = 0; j <= N; ++j) {
            if (i == 0 && j == 0) continue;
            int best = 0;
            if (i > 0) {
                // 第 i 个圆与 j 条直线、i-1 个圆各交 2 点，圆被切成 p 段
                int p = 2 * j + 2 * (i - 1);
                best = max(best, dp[i - 1][j] + max(1, p));
            }
            if (j > 0) {
                // 第 j 条直线与 2i 个圆交点、j-1 条直线相交，被切成 p+1 段
                int p = 2 * i + (j - 1);
                best = max(best, dp[i][j - 1] + p + 1);
            }
            dp[i][j] = best;
        }
    }
    cout << dp[N][N] << '\n';
    return 0;
}
