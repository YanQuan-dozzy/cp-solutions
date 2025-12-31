// 蓝桥杯 2024 省赛 C/C++ C 组 · F · 商品库存管理
//
// 题意：n 种商品初始库存 0，m 个区间加 1 操作。对每个操作，求「不执行它」时最终库存为 0 的商品数。
// 做法：差分求出每个商品被多少个操作覆盖（c_j）。不执行第 i 个操作后，商品 j 变 0 当且仅当
//       c_j == 1 且 j 只被第 i 个操作覆盖（即 j 在 [L_i, R_i] 内）。
//       设原本就是 0 的商品数为 Z，再对「c_j == 1」做前缀和，
//       答案_i = Z + (区间 [L_i, R_i] 内 c_j == 1 的个数)。
// 复杂度：O(n + m)
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<int> diff(n + 2, 0);
    vector<int> L(m), R(m);
    for (int i = 0; i < m; ++i) {
        scanf("%d %d", &L[i], &R[i]);
        ++diff[L[i]];
        --diff[R[i] + 1];
    }
    vector<int> cover(n + 1, 0);
    int cur = 0, zeros = 0;
    vector<int> pre1(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        cur += diff[i];
        cover[i] = cur;
        if (cur == 0) ++zeros;
        pre1[i] = pre1[i - 1] + (cur == 1 ? 1 : 0);
    }
    for (int i = 0; i < m; ++i)
        printf("%d\n", zeros + (pre1[R[i]] - pre1[L[i] - 1]));
    return 0;
}
