// 蓝桥杯 2024 省赛 C/C++ A 组 A · 五子棋对弈
//
// 题意：5×5 棋盘下满且和棋（横、竖、两条主对角线上都没有连续 5 个同色棋子）的局面有多少种。
//   白先手，25 格下满时白 13 子、黑 12 子。
// 做法：枚举「白棋占据哪 13 个格子」（Gosper 求组合，共 C(25,13)=5200300 种），
//   对 12 条长度恰为 5 的线（5 行 + 5 列 + 2 条主对角线）检查是否被同色占满。
// 复杂度：O(C(25,13) × 12) ≈ 6e7，秒级。
// 答案：3126376
#include <bits/stdc++.h>
using namespace std;

int main() {
    const int N = 25;
    int line[12];
    int cntLine = 0;
    for (int r = 0; r < 5; ++r) {              // 5 行
        int m = 0;
        for (int c = 0; c < 5; ++c) m |= 1 << (r * 5 + c);
        line[cntLine++] = m;
    }
    for (int c = 0; c < 5; ++c) {              // 5 列
        int m = 0;
        for (int r = 0; r < 5; ++r) m |= 1 << (r * 5 + c);
        line[cntLine++] = m;
    }
    int m = 0;                                 // 两条主对角线
    for (int i = 0; i < 5; ++i) m |= 1 << (i * 5 + i);
    line[cntLine++] = m;
    m = 0;
    for (int i = 0; i < 5; ++i) m |= 1 << (i * 5 + (4 - i));
    line[cntLine++] = m;

    long long ans = 0;
    int white = (1 << 13) - 1;                 // 白棋占据的格子集合（白 13 子）
    const int FULL = 1 << N;
    while (white < FULL) {
        bool ok = true;
        for (int i = 0; i < cntLine && ok; ++i) {
            int t = white & line[i];
            if (t == line[i] || t == 0) ok = false;   // 全白或全黑，分出胜负
        }
        if (ok) ++ans;
        // Gosper's hack：下一个含 13 个 1 的掩码
        int c = white & -white;
        int r = white + c;
        white = r | (((white ^ r) >> 2) / c);
    }
    printf("%lld\n", ans);
    return 0;
}
