// 平面分割（596）
// 20 个圆 + 20 条直线，求最多把平面分成多少块。
// 圆：第 i 个圆与前 i-1 个圆有 2(i-1) 个交点，被切成同样多的段，每段新分出一块。
// 直线：第 i 条直线与 20 个圆产生 40 个交点，与前 i-1 条直线产生 i-1 个交点，
//       合计 39+i 个交点、40+i 段，每段新分出一块。
// 复杂度：O(1)
#include <bits/stdc++.h>
using namespace std;

int main() {
    const int CIRCLES = 20, LINES = 20;
    long long parts = 2;                        // 第一个圆把平面分成 2 块
    for (int i = 2; i <= CIRCLES; ++i) parts += 2 * (i - 1);

    parts += 2 * CIRCLES;                       // 第一条直线：与 20 个圆相交
    for (int i = 2; i <= LINES; ++i) parts += 2 * CIRCLES + i;

    cout << parts << '\n';
    return 0;
}
