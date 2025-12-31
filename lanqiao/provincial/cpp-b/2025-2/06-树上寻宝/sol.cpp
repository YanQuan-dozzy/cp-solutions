// 蓝桥杯 2025 省赛 第二场 C/C++ B 组 · F · 树上寻宝
//
// 题意：从根 1 出发，每次最多走 k 步、每步走 1 条或 2 条边，停在哪个点就捡走它的物品
//       （每个物品只能捡一次），求能捡到的物品总价值。
// 做法：深度为 d 的点能在 <= k 步内到达  <=>  d 可写成不超过 k 个 1/2 之和  <=>  d <= 2k。
//       所以先求每个点到根的距离，把所有深度 <= 2k 的点的 w 加起来即可。
// 复杂度：O(n)。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int n;
    ll k;
    if (scanf("%d %lld", &n, &k) != 2) return 0;
    vector<ll> w(n + 1);
    for (int i = 1; i <= n; ++i) scanf("%lld", &w[i]);
    vector<vector<int>> g(n + 1);
    for (int i = 1; i < n; ++i) {
        int u, v;
        scanf("%d %d", &u, &v);
        g[u].push_back(v);
        g[v].push_back(u);
    }
    const ll limit = 2 * k;               // 最远能到的深度
    vector<ll> dep(n + 1, -1);
    vector<int> st{1};
    dep[1] = 0;
    ll ans = 0;
    while (!st.empty()) {                 // 从根出发的迭代式 DFS
        int u = st.back();
        st.pop_back();
        if (dep[u] <= limit) ans += w[u]; // 深度够近就能捡到
        for (int v : g[u]) {
            if (dep[v] == -1) {
                dep[v] = dep[u] + 1;
                st.push_back(v);
            }
        }
    }
    printf("%lld\n", ans);
    return 0;
}
