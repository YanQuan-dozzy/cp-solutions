// 蓝桥杯 2026 省赛 C/C++ C 组 · F · 基态坍缩
//
// 题意：链上有 N 个节点，能级 A_i。双方轮流把「末端节点」的能级改成任意更小的非负整数，
//       改成 0 则该节点被移除、前一个节点成为末端；轮到却无节点可操作者输，L 先手。
// 做法：记状态 s。末端能级 >= 2 时必胜（可把末端改成 1，把必败态丢给对手；或直接消掉）。
//       末端为 1 时只有一种走法（消掉它），胜负与去掉末端后的局面相反。
//       于是只数末尾连续 1 的个数 t：
//         - 若全为 1：胜负按 N 的奇偶交替，N 奇数时先手（L）胜；
//         - 否则：最前面的那个非 1 节点（>=2）是必胜态，往前每多一个 1 就反转一次，
//           L 胜 ⇔ t 为偶数。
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
