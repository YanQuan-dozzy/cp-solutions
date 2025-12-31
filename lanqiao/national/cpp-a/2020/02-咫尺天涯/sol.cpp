// 蓝桥杯 2020 国赛 C/C++ A 组 · B · 咫尺天涯
// 做法：递归求出每个格子在皮亚诺曲线上的序号 rank；
//       距离和 S_k = 9·S_{k-1} + 跨块邻接对距离和，跨块对只枚举相邻大块边界上的格子
// 复杂度：12 阶，跨块对 O(12·3^11)，递归序号 O(12)
// 答案：184731576397539360
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;

ull pw[13];

// k 阶曲线上坐标 (x,y) 的 0 基序号
ull rankAt(int k, ull x, ull y) {
    if (k == 0) return 0;
    ull s = pw[k - 1];
    ull bx = x / s, by = y / s;
    ull rx = x % s, ry = y % s;
    int t; ull sx, sy;
    if (bx == 0 && by == 0)      { t = 0; sx = rx;          sy = ry; }
    else if (bx == 0 && by == 1)  { t = 1; sx = s - 1 - rx; sy = ry; }
    else if (bx == 0 && by == 2)  { t = 2; sx = rx;          sy = ry; }
    else if (bx == 1 && by == 2) { t = 3; sx = rx;          sy = s - 1 - ry; }
    else if (bx == 1 && by == 1) { t = 4; sx = s - 1 - rx; sy = s - 1 - ry; }
    else if (bx == 1 && by == 0)  { t = 5; sx = rx;          sy = s - 1 - ry; }
    else if (bx == 2 && by == 0)  { t = 6; sx = rx;          sy = ry; }
    else if (bx == 2 && by == 1)  { t = 7; sx = s - 1 - rx; sy = ry; }
    else                          { t = 8; sx = rx;          sy = ry; }
    return (ull)t * s * s + rankAt(k - 1, sx, sy);
}

ull diff(int k, ull x1, ull y1, ull x2, ull y2) {
    ull a = rankAt(k, x1, y1), b = rankAt(k, x2, y2);
    return a > b ? a - b : b - a;
}

// 第 k 层跨大块边界的邻接对距离和
ull crossSum(int k) {
    ull s = pw[k - 1];
    ull total = 0;
    for (int bx = 0; bx <= 1; ++bx)
        for (int by = 0; by <= 2; ++by)
            for (ull t = 0; t < s; ++t)
                total += diff(k, bx * s + s - 1, by * s + t,
                              (bx + 1) * s, by * s + t);
    for (int by = 0; by <= 1; ++by)
        for (int bx = 0; bx <= 2; ++bx)
            for (ull t = 0; t < s; ++t)
                total += diff(k, bx * s + t, by * s + s - 1,
                              bx * s + t, (by + 1) * s);
    return total;
}

int main() {
    pw[0] = 1;
    for (int i = 1; i <= 12; ++i) pw[i] = pw[i - 1] * 3;
    ull S = 24;  // 1 阶距离和
    for (int k = 2; k <= 12; ++k) S = 9 * S + crossSum(k);
    cout << S << "\n";
    return 0;
}
