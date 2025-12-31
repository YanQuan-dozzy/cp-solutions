// 蓝桥杯 2026 省赛 研究生组 · F · 基态坍缩
//
// 题意：链上 N 个节点，能级 A_i。轮流把「末端节点」改成更小的非负整数，改成 0 则剥离；
//       轮到却无节点可操作者输，L 先手。判断胜者。
// 做法：末端能级 >= 2 是必胜态（可改成 1，把必败态丢给对手）；末端为 1 时只有一种走法，
//       胜负与「去掉末端」相反。于是只数末尾连续 1 的个数 t：
//         全为 1：N 奇数时 L 胜；否则 t 为偶数时 L 胜。
// 复杂度：O(N)
#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n;
        scanf("%d", &n);
        vector<int> a(n);
        bool allOne = true;
        for (int i = 0; i < n; ++i) {
            scanf("%d", &a[i]);
            if (a[i] != 1) allOne = false;
        }
        bool winL;
        if (allOne) {
            winL = (n % 2 == 1);
        } else {
            int t = 0;
            for (int i = n - 1; i >= 0 && a[i] == 1; --i) ++t;
            winL = (t % 2 == 0);
        }
        puts(winL ? "L" : "Q");
    }
    return 0;
}
