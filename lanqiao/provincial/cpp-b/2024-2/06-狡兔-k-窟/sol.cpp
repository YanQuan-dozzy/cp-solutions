// 蓝桥杯 2024 省赛 第二场 C/C++ B 组 · F · 狡兔 k 窟
//
// 题意：n 个出入口构成一棵边权为 1 的树，第 i 个出入口属于洞窟 c_i，同洞窟任意两个出入口之间
//   可以"免费"通行（进出洞窟不花地面距离）。m 次询问，求 s 到 t 的最短地面距离。
// 做法：把"同色免费"看成 0 权边，直接在"树边权 1 + 同色边权 0"的图上跑 0-1 BFS。
//   每个询问从 s 出发，出队 v 时若洞窟 c_v 还没展开，就把该洞窟所有出入口以同样的距离入队（0 权），
//   树上的邻点以 dist+1 入队；这样每个询问 O(n)，总复杂度 O(n·m)（n,m <= 5000，实测 < 0.1s）。
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<int> c(n + 1);
    int maxc = 0;
    for (int i = 1; i <= n; ++i) { scanf("%d", &c[i]); maxc = max(maxc, c[i]); }
    vector<vector<int>> adj(n + 1);
    for (int i = 1; i < n; ++i) {
        int u, v;
        scanf("%d %d", &u, &v);
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<vector<int>> byColor(maxc + 1);
    for (int i = 1; i <= n; ++i) byColor[c[i]].push_back(i);

    const int INF = 1e9;
    vector<int> dist(n + 1, INF);
    vector<char> colUsed(maxc + 1, 0);
    deque<int> dq;
    while (m--) {
        int s, t;
        scanf("%d %d", &s, &t);
        for (int i = 1; i <= n; ++i) dist[i] = INF;
        for (int i = 0; i <= maxc; ++i) colUsed[i] = 0;
        dq.clear();
        dist[s] = 0;
        dq.push_back(s);
        while (!dq.empty()) {
            int v = dq.front();
            dq.pop_front();
            if (v == t) break;
            int cc = c[v];
            if (!colUsed[cc]) {                    // 洞窟 cc 整体 0 代价到达
                colUsed[cc] = 1;
                for (int u : byColor[cc])
                    if (dist[u] > dist[v]) { dist[u] = dist[v]; dq.push_front(u); }
            }
            for (int u : adj[v])
                if (dist[u] > dist[v] + 1) { dist[u] = dist[v] + 1; dq.push_back(u); }
        }
        printf("%d\n", dist[t]);
    }
    return 0;
}
