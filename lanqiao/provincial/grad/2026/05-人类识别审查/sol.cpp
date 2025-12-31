// 蓝桥杯 2026 省赛 研究生组 · E · 人类识别审查
//
// 题意：N 个智能体，第 i 个声称「人类数量 K ∈ [a_i, b_i]」。人类说真话、AI 说假话，
//       求最大可能的 K（无解输出 -1）。
// 做法：K 确定后，说真话的人恰好是区间包含 K 的那些智能体，而人类数量必须等于说真话的人数，
//       所以 K 合法 ⇔ cnt(K) == K。差分求出每个 K 的 cnt，取满足条件的最大 K。
// 复杂度：O(N)
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> d(n + 2, 0);
    for (int i = 0; i < n; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        ++d[a];
        --d[b + 1];
    }
    int cur = 0, ans = -1;
    for (int K = 0; K <= n; ++K) {
        cur += d[K];
        if (cur == K) ans = K;      // K 递增，最后一次成立的就是最大解
    }
    printf("%d\n", ans);
    return 0;
}
