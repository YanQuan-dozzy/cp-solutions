// 蓝桥杯 2025 国赛 研究生组 · N · 哨兵
// 题意：树中部署 A,B,C 三组哨兵（同城可重复），满足 dist(A,B)=dist(A,C)，求最大 dist(B,C)。
// 做法：固定 A。要让 B,C 到 A 等距且 dist(B,C) 最大，B,C 应位于 A 的两个不同分支，
//       此时 dist(B,C)=2r（r 为到 A 的距离）。对每个 A 求各分支最远距离，取最大的两个，
//       候选答案为 2*次大分支深度。枚举所有 A 取最大值。
// 复杂度：O(n^2)，n<=5000。
#include <bits/stdc++.h>
using namespace std;

int n;
vector<vector<int>> g;

// 从 u（parent 为 p）出发的分支最大深度
int depth(int u, int p) {
    int mx = 0;
    for (int v : g[u]) {
        if (v == p) continue;
        mx = max(mx, 1 + depth(v, u));
    }
    return mx;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    g.assign(n + 1, {});
    for (int i = 1; i < n; ++i) {
        int u, v; cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    int ans = 0;
    for (int a = 1; a <= n; ++a) {
        vector<int> d;
        for (int v : g[a]) d.push_back(1 + depth(v, a));
        sort(d.rbegin(), d.rend());
        if (d.size() >= 2) ans = max(ans, 2 * d[1]);
    }
    cout << ans << "\n";
    return 0;
}
