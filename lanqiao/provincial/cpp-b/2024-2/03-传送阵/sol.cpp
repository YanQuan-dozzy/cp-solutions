// 蓝桥杯 2024 省赛 第二场 C/C++ B 组 · C · 传送阵
//
// 题意：a 是 1..n 的排列，从某个传送阵进入后一直沿 i -> a_i 走；允许在某个 j 处用一次魔法走到
//   j-1 或 j+1 再继续沿 a 走。问最多能到达多少个不同的传送阵。
// 做法：a 是排列，所以函数图只是一堆互不相交的环；从 v 出发必然恰好走遍 v 所在的整个环。
//   用一次魔法后到达的节点集 = 环(v) ∪ 环(w)。于是对每条相邻边 (i, i+1)，若 i、i+1 属于不同环，
//   候选答案是 size(环i) + size(环i+1)，再与最大环长取 max。
// 复杂度：O(n)。
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1000005;
int a[MAXN], cid[MAXN], csz[MAXN];
bool vis[MAXN];

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; ++i) scanf("%d", &a[i]);

    int cc = 0;                                   // 环编号
    for (int i = 1; i <= n; ++i) {
        if (vis[i]) continue;
        int cnt = 0, u = i;
        while (!vis[u]) { vis[u] = true; cid[u] = cc; ++cnt; u = a[u]; }
        csz[cc++] = cnt;
    }

    int ans = 0;
    for (int c = 0; c < cc; ++c) ans = max(ans, csz[c]);   // 不用魔法
    for (int i = 1; i < n; ++i)                            // 在 i 处用魔法跳到 i+1
        if (cid[i] != cid[i + 1])
            ans = max(ans, csz[cid[i]] + csz[cid[i + 1]]);
    printf("%d\n", ans);
    return 0;
}
