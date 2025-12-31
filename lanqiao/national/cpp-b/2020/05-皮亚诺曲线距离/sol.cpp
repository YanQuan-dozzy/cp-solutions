// 蓝桥杯 2020 国赛 C/C++ B 组 · E · 皮亚诺曲线距离
// 做法：把坐标递归映射为曲线上的序号 rank，两点沿曲线距离 = |rank1 - rank2|；
//       每层按 3×3 大块的访问顺序编号，块内按奇偶做镜像翻转。
// 复杂度：递归 O(k)；坐标 ≤ 10^18，有效阶数约 38，高位外层大块只能是 (0,0)。
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;

ull pw[40];

// 求坐标 (x,y) 在 k 阶皮亚诺曲线上的序号（从 0 开始）
ull rankAt(int k, ull x, ull y) {
    if (k == 0) return 0;
    // 坐标不超过 10^18，更高阶的外层大块只能落在 (0,0)，直接降阶
    if (k > 39) return rankAt(k - 1, x, y);
    ull s = pw[k - 1];
    ull bx = x / s, by = y / s;
    ull rx = x % s, ry = y % s;
    int t; ull sx, sy;
    if      (bx == 0 && by == 0) { t = 0; sx = rx;          sy = ry; }
    else if (bx == 0 && by == 1) { t = 1; sx = s - 1 - rx; sy = ry; }
    else if (bx == 0 && by == 2) { t = 2; sx = rx;          sy = ry; }
    else if (bx == 1 && by == 2) { t = 3; sx = rx;          sy = s - 1 - ry; }
    else if (bx == 1 && by == 1) { t = 4; sx = s - 1 - rx; sy = s - 1 - ry; }
    else if (bx == 1 && by == 0) { t = 5; sx = rx;          sy = s - 1 - ry; }
    else if (bx == 2 && by == 0) { t = 6; sx = rx;          sy = ry; }
    else if (bx == 2 && by == 1) { t = 7; sx = s - 1 - rx; sy = ry; }
    else                          { t = 8; sx = rx;          sy = ry; }
    return (ull)t * s * s + rankAt(k - 1, sx, sy);
}

int main() {
    pw[0] = 1;
    for (int i = 1; i < 39; ++i) pw[i] = pw[i - 1] * 3;

    int k;
    ull x1, y1, x2, y2;
    cin >> k >> x1 >> y1 >> x2 >> y2;
    ull a = rankAt(k, x1, y1);
    ull b = rankAt(k, x2, y2);
    cout << (a > b ? a - b : b - a) << "\n";
    return 0;
}
