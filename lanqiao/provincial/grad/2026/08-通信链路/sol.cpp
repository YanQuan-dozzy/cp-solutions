// 蓝桥杯 2026 省赛 研究生组 · H · 通信链路
//
// 题意：无向图，每条边 x->y 耗时 w、y->x 耗时 20-w。对每个有序点对 (u,v)（u≠v），把「存在
//       一条路径其总耗时个位数为 k」的 k 都统计一次，求 k=0..9 各有几个点对。
// 做法：mod 10 下反向边的权恰为 -w，所以路径和可写成势之差：
//       对每个连通块做 DFS 求势 p（沿树边累加 w），非树边给出环和 c = p[u]+w-p[v]，
//       所有环和生成子群 H = gcd(c, 10)。于是 u->v 可达的个位数集合
//       = (p[v]-p[u] + {0,H,2H,...}) mod 10。
//       按势值分 10 个桶计数，块内 cnt[a]*cnt[b] 个点对（a==b 时是 cnt*(cnt-1)）各贡献 |H| 个余数。
// 复杂度：O(n + m)
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<int> head(n + 1, -1), nxt(2 * m), to(2 * m), wt(2 * m);
    int ec = 0;
    auto addEdge = [&](int u, int v, int w) {
        to[ec] = v; wt[ec] = w; nxt[ec] = head[u]; head[u] = ec++;
    };
    for (int i = 0; i < m; ++i) {
        int x, y, w;
        scanf("%d %d %d", &x, &y, &w);
        addEdge(x, y, w % 10);
        addEdge(y, x, (20 - w) % 10);
    }

    vector<int> pot(n + 1, 0), comp(n + 1, -1);
    vector<char> vis(n + 1, 0);
    ll res[10] = {0};
    vector<int> nodes;

    for (int s = 1; s <= n; ++s) {
        if (vis[s]) continue;
        // 收集连通块并计算势
        nodes.clear();
        int g = 0;
        vector<int> st{s};
        vis[s] = 1;
        pot[s] = 0;
        while (!st.empty()) {
            int u = st.back(); st.pop_back();
            nodes.push_back(u);
            for (int e = head[u]; e != -1; e = nxt[e]) {
                int v = to[e];
                if (!vis[v]) {
                    vis[v] = 1;
                    pot[v] = (pot[u] + wt[e]) % 10;
                    st.push_back(v);
                } else {
                    int c = ((pot[u] + wt[e] - pot[v]) % 10 + 10) % 10;
                    g = __gcd(g, c);
                }
            }
        }
        int step = __gcd(g, 10);
        if (step == 10) step = 0;                 // 无环（或环和恒为 0）=> 只有唯一余数
        int bucket[10] = {0};
        for (int u : nodes) ++bucket[pot[u]];
        for (int a = 0; a < 10; ++a) {
            if (!bucket[a]) continue;
            for (int b = 0; b < 10; ++b) {
                if (!bucket[b]) continue;
                ll pairs = (a == b) ? 1LL * bucket[a] * (bucket[a] - 1) : 1LL * bucket[a] * bucket[b];
                if (!pairs) continue;
                int base = (b - a + 10) % 10;
                if (step == 0) {
                    res[base] += pairs;
                } else {
                    for (int h = 0; h < 10; h += step) res[(base + h) % 10] += pairs;
                }
            }
        }
    }
    for (int k = 0; k < 10; ++k) printf("%lld\n", res[k]);
    return 0;
}
