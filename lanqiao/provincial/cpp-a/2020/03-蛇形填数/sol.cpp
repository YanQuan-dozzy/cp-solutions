// 蓝桥杯 2020 省赛 C/C++ A 组 · C · 蛇形填数
//
// 题意：按题图的蛇形顺序把 1,2,3,... 填进无限大矩阵，求第 20 行第 20 列的数。
// 做法：直接模拟按副对角线（r + c = s）填数，s 为偶数时从下往上、奇数时从上往下，
//       开一个 40×40 矩阵填完取 m[19][19]。
// 复杂度 O(N^2)，N = 40。答案：761（也可用公式 2n^2 - 2n + 1 在 n = 20 处得到 761）。
#include <bits/stdc++.h>
using namespace std;

const int N = 40;
int m[N][N];

int main() {
    int cur = 1;
    for (int s = 0; s <= 2 * N - 2; ++s) {
        int lo = max(0, s - (N - 1)), hi = min(s, N - 1);
        if (s % 2 == 0) {
            // 偶数号对角线：从右下往左上走
            for (int r = hi; r >= lo; --r) m[r][s - r] = cur++;
        } else {
            // 奇数号对角线：从左上往右下走
            for (int r = lo; r <= hi; ++r) m[r][s - r] = cur++;
        }
    }
    printf("%d\n", m[19][19]);
    return 0;
}
