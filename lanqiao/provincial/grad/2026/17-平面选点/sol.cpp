// 蓝桥杯 2026 省赛 研究生组 · Q · 平面选点
//
// 题意：A=(0,0)，统计 0<=x,y<=2026 的整点中，不重合、不等于 A、且与 A 构成面积为整数（含共线
//       面积 0）的点对 {B,C} 数量。
// 做法：面积 = |x_B*y_C - x_C*y_B| / 2，是整数 ⇔ 叉积为偶。总数 C(M,2) 减去叉积为奇的对数。
//       按 (x 奇偶, y 奇偶) 四类计数：偶坐标 1014 个、奇坐标 1013 个，(偶,偶) 类要去掉原点。
//       叉积为奇只发生在 (偶,奇)-(奇,偶)、(偶,奇)-(奇,奇)、(奇,偶)-(奇,奇) 三类跨类组合。
// 复杂度：O(1)
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    const ll N = 2027;                      // 0..2026
    const ll xe = (N + 1) / 2, xo = N / 2;  // 偶坐标个数 1014、奇坐标个数 1013
    ll cnt[2][2] = {{xe * xe - 1, xe * xo}, // (偶,偶) 去掉原点
                    {xo * xe, xo * xo}};
    ll tot = N * N - 1, oddPairs = 0;
    int cell[4][2] = {{0, 0}, {0, 1}, {1, 0}, {1, 1}};
    for (int i = 0; i < 4; ++i)
        for (int j = i; j < 4; ++j) {
            int *p = cell[i], *q = cell[j];
            if ((p[0] * q[1] + q[0] * p[1]) % 2 == 0) continue;   // 叉积为偶，不扣
            if (i == j) oddPairs += cnt[p[0]][p[1]] * (cnt[p[0]][p[1]] - 1) / 2;
            else oddPairs += cnt[p[0]][p[1]] * cnt[q[0]][q[1]];
        }
    printf("%lld\n", tot * (tot - 1) / 2 - oddPairs);   // 5277593321988
    return 0;
}
