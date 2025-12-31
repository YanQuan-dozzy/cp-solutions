// 公路（21225）
// 树上每条边有个颜色（收费站），统计「有多少对点 (u,v) 的路径上至少缺一种颜色」。
// 反过来算：总对数 = 颜色数 * n(n-1)；对每种颜色，路径上完全没有该颜色的点对
// 等于该颜色在树上切出来的各个连通块内部的点对数之和，用总数减掉即为答案。
// 做法：两遍 DFS —— 先求子树大小，再按颜色维护「当前连通块大小」，回溯时结算。
// 复杂度：O(n + 颜色数)
#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 500010;

int n;
long long bad;                                  // 不需要通行证的点对数（待从总数里减掉）
vector<pair<int, int>> g[MAXN];                 // (邻点, 边颜色)
int subtree[MAXN];
int blockSize[MAXN];                            // 某颜色当前所在连通块的大小
bool colorSeen[MAXN];
int colorCount;

void calcSize(int u, int parent) {
    subtree[u] = 1;
    for (auto [v, w] : g[u]) {
        if (v == parent) continue;
        calcSize(v, u);
        subtree[u] += subtree[v];
    }
}

void solve(int u, int parent) {
    for (auto [v, w] : g[u]) {
        if (v == parent) continue;

        int saved = blockSize[w];               // 进入 v 之前，颜色 w 的连通块大小
        blockSize[w] = subtree[v];              // 断掉 (u,v) 后，v 侧的同色块就是整棵子树

        solve(v, u);

        bad += 1LL * blockSize[w] * (blockSize[w] - 1) / 2 * 2;   // 结算 v 侧残余块（无序点对 *2）
        blockSize[w] = saved - subtree[v];      // 回到 u 后，u 侧同色块要扣掉 v 子树
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    if (n == 1) { cout << 0 << '\n'; return 0; }

    for (int i = 0; i < n - 1; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        g[u].push_back({v, w});
        g[v].push_back({u, w});
        if (!colorSeen[w]) {
            colorSeen[w] = true;
            ++colorCount;
        }
    }
    for (int c = 1; c < MAXN; ++c)
        if (colorSeen[c]) blockSize[c] = n;     // 起初每种颜色都把整棵树连成一块

    calcSize(1, 0);
    solve(1, 0);

    for (int c = 1; c < MAXN; ++c)              // 根所在的同色块最后结算
        if (colorSeen[c]) bad += 1LL * blockSize[c] * (blockSize[c] - 1) / 2 * 2;

    cout << 1LL * colorCount * n * (n - 1) - bad << '\n';
    return 0;
}
