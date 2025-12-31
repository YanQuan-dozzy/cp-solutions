// 蓝桥杯 2024 省赛 研究生组 · I · 商品库存管理
//
// 题意：n 种商品初始库存 0，m 个区间加 1 操作。对每个操作，求「不执行它」时库存仍为 0 的
//       商品种类数。（与 2024 省赛 C 组 F 题同题）
// 做法：差分求出覆盖次数 c_j；答案 = (原本 c_j==0 的个数) + 区间 [L,R] 内 c_j==1 的个数，
//       后者用「c_j==1」的前缀和 O(1) 查询。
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
    vector<int> pre1(n + 1, 0);
    int cur = 0, zeros = 0;
    for (int i = 1; i <= n; ++i) {
        cur += diff[i];
        if (cur == 0) ++zeros;
        pre1[i] = pre1[i - 1] + (cur == 1 ? 1 : 0);
    }
    for (int i = 0; i < m; ++i)
        printf("%d\n", zeros + (pre1[R[i]] - pre1[L[i] - 1]));
    return 0;
}
