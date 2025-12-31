// 蓝桥杯 2026 省赛 C/C++ C 组 · E · 纯粹魔药
//
// 题意：m 个数，每次可把某个数 x 变成它的正约数个数 d(x)，可任意次（也可不操作）。
//       问能否让所有数的乘积恰为质数。
// 做法：乘积为质数 ⇔ 恰好一个因子是质数、其余因子全为 1。
//       而“变成 1”只有本来就等于 1 才行（x >= 2 时 d(x) >= 2，永远不可能降到 1）；
//       x >= 2 的数反复取 d(x) 一定严格下降（合数）或停在素数 2，所以**任何** x >= 2
//       都能变成质数。
//       因此答案：恰有一个 v_i > 1 时输出 YES，否则 NO。
// 复杂度：O(m)
#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int m;
        scanf("%d", &m);
        int big = 0;
        for (int i = 0; i < m; ++i) {
            unsigned long long v;
            scanf("%llu", &v);
            if (v > 1) ++big;
        }
        puts(big == 1 ? "YES" : "NO");
    }
    return 0;
}
