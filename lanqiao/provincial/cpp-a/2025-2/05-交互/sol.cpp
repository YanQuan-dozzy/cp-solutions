// 蓝桥杯 2025 省赛 第二场 C/C++ A 组 · E · 交互
// 题意：给定 n 组询问 (l,r,p,q,ans)，要求存在数组 a[1..m] 使每组都满足
//       min_{l..r} a[x] - max_{p..q} a[y] >= ans，即对任意 x∈[l,r]、y∈[p,q] 都有 a[x]-a[y] >= ans。
//       求 max a - min a 可能的最小值；无解输出 No Solution。
// 做法：差分约束（最长路）。每条 a[x] >= a[y] + ans 是一条边 y --ans--> x；
//       同权重的完全二部边用辅助点 U 压缩：y --ans--> U --0--> x（y∈[p,q]，x∈[l,r]）。
//       所有点初值 0（相当于超级源），跑最长路，dist 逐点取到最小可行势能，
//       答案 = max dist（至少有一个点保持 0）。最长路出现正环即无解。
// 复杂度 建图 O(200n)，SPFA 松弛 O(V·E) 最坏、实际远快（V<=10500，E<=1e5+）。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    int V = m + n;                       // 0..m-1 为位置，m..m+n-1 为每组询问的辅助点
    vector<vector<pair<int, int>>> g(V);
    for (int i = 0; i < n; ++i) {
        int l, r, p, q, ans;
        scanf("%d %d %d %d %d", &l, &r, &p, &q, &ans);
        --l; --r; --p; --q;
        int u = m + i;
        for (int y = p; y <= q; ++y) g[y].push_back({u, ans});
        for (int x = l; x <= r; ++x) g[u].push_back({x, 0});
    }
    vector<ll> dist(V, 0);
    vector<int> times(V, 0);
    vector<char> inq(V, 1);
    deque<int> dq;
    for (int i = 0; i < V; ++i) dq.push_back(i);     // 全部入队，初值 0
    bool bad = false;
    while (!dq.empty()) {
        int u = dq.front();
        dq.pop_front();
        inq[u] = 0;
        for (auto &e : g[u]) {
            int v = e.first, w = e.second;
            if (dist[v] < dist[u] + w) {
                dist[v] = dist[u] + w;
                if (++times[v] > V) { bad = true; break; }   // 松弛超过 V 次 => 正环
                if (!inq[v]) { inq[v] = 1; dq.push_back(v); }
            }
        }
        if (bad) break;
    }
    if (bad) { puts("No Solution"); return 0; }
    ll mx = 0;
    for (int i = 0; i < m; ++i) mx = max(mx, dist[i]);
    printf("%lld\n", mx);
    return 0;
}
