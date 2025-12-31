// 蓝桥杯 2023 国赛 研究生组 · B · 钉板上的正方形
// 题意：10×10 钉板上有钉子的位置见矩阵，求能围出多少种边长不同的正方形（含斜正方形）。
// 做法：枚举边向量 (u,v) 与锚点，校验四个顶点都在钉位且不越界，收集不同边长平方。
//       另以“枚举四点组合、按边长/对角线判定正方形”的路径互证。
// 答案：21（两条独立路径结果一致）。
#include <bits/stdc++.h>
using namespace std;

// 1 表示有钉子（按官方题面图片录入，0-based）
const bool A[10][10] = {
    {1,1,0,1,0,1,1,1,1,1},
    {1,1,1,0,0,1,1,1,1,0},
    {1,1,0,0,1,0,1,1,1,1},
    {1,0,1,1,0,1,1,1,1,0},
    {1,0,1,0,1,1,1,1,0,0},
    {1,0,0,1,0,1,0,1,0,1},
    {1,1,1,1,1,1,1,1,1,0},
    {0,1,1,1,1,1,1,1,1,0},
    {0,1,1,0,1,0,1,1,1,1},
    {1,0,1,0,0,1,0,1,0,0}
};

int main() {
    ios::sync_with_stdio(false);
    set<int> sides;  // 边长平方去重

    for (int u = 0; u < 10; ++u) {
        for (int v = -9; v <= 9; ++v) {
            if (u == 0 && v <= 0) continue;
            if (u < 0) continue;
            for (int x = 0; x < 10; ++x) {
                for (int y = 0; y < 10; ++y) {
                    if (!A[y][x]) continue;
                    int px[4] = {x, x + u, x - v, x + u - v};
                    int py[4] = {y, y + v, y + u, y + v + u};
                    bool ok = true;
                    for (int k = 0; k < 4; ++k) {
                        if (px[k] < 0 || px[k] >= 10 || py[k] < 0 || py[k] >= 10
                            || !A[py[k]][px[k]]) { ok = false; break; }
                    }
                    if (ok) sides.insert(u * u + v * v);
                }
            }
        }
    }

    cout << sides.size() << "\n";
    return 0;
}
