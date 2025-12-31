// 蓝桥杯 2021 省赛第二场 C/C++ A 组 · D · 城邦
//
// 题意：2021 个点的完全图，边权 w(a,b) = 两编号按十进制对齐（缺位补 0）后，
//       各位数字不同时该位两个数字之和；要求用 2020 条边把所有点连通 ⇒ 求最小生成树总权。
// 做法：点数只有 2021，用朴素 Prim：每轮选离树最近的未访问点，只用它的编号 O(7) 现算
//       到其余点的边权，不必把 2×10⁶ 条边都存下来。
// 复杂度：O(n²·7) ≈ 3×10⁷。
// 答案：4046
#include <bits/stdc++.h>
using namespace std;

const int N = 2021;

int w(int a, int b) {
    int s = 0;
    while (a || b) {                        // 从低位起对齐，缺位当 0
        int da = a % 10, db = b % 10;
        if (da != db) s += da + db;
        a /= 10;
        b /= 10;
    }
    return s;
}

int main() {
    vector<int> dis(N + 1, INT_MAX);
    vector<char> vis(N + 1, 0);
    dis[1] = 0;
    long long tot = 0;
    for (int it = 0; it < N; ++it) {
        int u = -1;
        for (int i = 1; i <= N; ++i)
            if (!vis[i] && (u < 0 || dis[i] < dis[u])) u = i;
        vis[u] = 1;
        tot += dis[u];
        for (int v = 1; v <= N; ++v) {
            if (vis[v]) continue;
            int ww = w(u, v);
            if (ww < dis[v]) dis[v] = ww;
        }
    }
    printf("%lld\n", tot);
    return 0;
}
