// 蓝桥杯 2020 省赛 第三场 C/C++ B 组 · H · 限高杆
// 组别：C/C++ A 组 · C/C++ B 组（洛谷 P8724）
//
// 题意：n 个路口、m 段无向路（长度 c）。d = 1 的路段有限高杆、货车无法通过；现在最多
//       拆除两段路的限高杆，问从 1 到 n 的最短路最多能缩短多少。
// 做法：分层图 + Dijkstra。状态 (v, k) 表示「已拆除 k 段限高杆（k = 0,1,2）走到 v」。
//       无边高杆的边：同层松弛 (u,k)->(v,k)；有高杆的边：要么不走，要么付一次「拆除次数」
//       松弛 (u,k)->(v,k+1)（k < 2）。令 d0 = 层 0 的 dist[n]（不拆任何高杆），
//       答案 = d0 - min_{k<=2} dist[n][k]。
// 复杂度：O((n + m) log n)，三层常数。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll INF = (ll)4e18;

// 快速读入（m <= 1e5，共 4m 个整数，scanf 偏慢）
namespace IO {
static char buf[1 << 16];
static int len = 0, pos = 0;
static inline int gc() {
    if (pos == len) {
        len = (int)fread(buf, 1, sizeof(buf), stdin);
        pos = 0;
        if (len <= 0) return 0;
    }
    return buf[pos++];
}
static inline bool readInt(int &x) {
    int c = gc();
    while (c && (c < '0' || c > '9') && c != '-') c = gc();
    if (!c) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    if (neg) x = -x;
    return true;
}
}  // namespace IO

int main() {
    int n, m;
    if (!IO::readInt(n) || !IO::readInt(m)) return 0;
    struct E { int to, w, gate; };
    vector<vector<E>> G(n + 1);
    for (int i = 0; i < m; ++i) {
        int a, b, c, d;
        IO::readInt(a); IO::readInt(b); IO::readInt(c); IO::readInt(d);
        G[a].push_back({b, c, d});
        G[b].push_back({a, c, d});
    }

    // dist[k][v]
    vector<array<ll, 3>> dist(n + 1);
    for (int v = 1; v <= n; ++v) dist[v] = {INF, INF, INF};
    // 堆元素：(距离, 路口, 已拆数)
    priority_queue<array<ll, 3>, vector<array<ll, 3>>, greater<array<ll, 3>>> pq;
    dist[1][0] = 0;
    pq.push({0, 1, 0});
    while (!pq.empty()) {
        auto cur = pq.top();
        pq.pop();
        ll d = cur[0];
        int u = (int)cur[1], k = (int)cur[2];
        if (d != dist[u][k]) continue;
        for (const E &e : G[u]) {
            if (e.gate == 0) {                        // 没有限高杆：原样通过
                if (d + e.w < dist[e.to][k]) {
                    dist[e.to][k] = d + e.w;
                    pq.push({dist[e.to][k], e.to, (ll)k});
                }
            } else if (k < 2) {                       // 有限高杆：拆掉它，消耗一次机会
                if (d + e.w < dist[e.to][k + 1]) {
                    dist[e.to][k + 1] = d + e.w;
                    pq.push({dist[e.to][k + 1], e.to, (ll)(k + 1)});
                }
            }
        }
    }

    ll d0 = dist[n][0];                               // 一律不拆高杆时的最短路
    ll best = min(dist[n][0], min(dist[n][1], dist[n][2]));
    printf("%lld\n", d0 - best);
    return 0;
}
