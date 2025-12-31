// 蓝桥杯 2025 国赛 C/C++ A 组 · J · 公路
// 思路：对每个公司（颜色）c，删去所有 c 色公路后，原树分成若干连通块。
// 两点路径经过至少一条 c 色公路 ⇔ 两点不在同一连通块。
// 因此需要申请 c 通行证的有序对数 = n(n-1) - Σ s(s-1)（s 为各连通块大小）。
// 按颜色分组并查集，处理完一种颜色即回滚并查集。总边数 n-1，复杂度 O(n α(n))。
#include <bits/stdc++.h>
using namespace std;

int n;
vector<int> parent_, sz_;

int find(int x) {
    while (parent_[x] != x) { parent_[x] = parent_[parent_[x]]; x = parent_[x]; }
    return x;
}
void unite(int a, int b) {
    a = find(a); b = find(b);
    if (a == b) return;
    if (sz_[a] < sz_[b]) swap(a, b);
    parent_[b] = a; sz_[a] += sz_[b];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    vector<vector<pair<int, int>>> edges(n + 1);
    for (int i = 1; i < n; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        edges[w].push_back({u, v});
    }
    parent_.resize(n + 1);
    sz_.assign(n + 1, 1);
    for (int i = 1; i <= n; ++i) parent_[i] = i;

    long long ans = 0;
    vector<int> touched, roots;
    vector<int> stamp(n + 1, 0);
    int cur = 0;
    for (int c = 1; c <= n; ++c) {
        if (edges[c].empty()) continue;
        ++cur;
        touched.clear();
        for (auto [u, v] : edges[c]) {
            unite(u, v);
            touched.push_back(u);
            touched.push_back(v);
        }
        long long avoid = 0;
        roots.clear();
        for (int v : touched) {
            int r = find(v);
            if (stamp[r] != cur) {
                stamp[r] = cur;
                roots.push_back(r);
            }
        }
        for (int r : roots) avoid += (long long)sz_[r] * (sz_[r] - 1);
        ans += (long long)n * (n - 1) - avoid;
        // 回滚并查集
        for (int v : touched) { parent_[v] = v; sz_[v] = 1; }
    }
    cout << ans << '\n';
    return 0;
}
