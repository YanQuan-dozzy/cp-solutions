#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> p;
    explicit DSU(int n = 0) : p(n + 1) { iota(p.begin(), p.end(), 0); }
    int find(int x) { while (p[x] != x) x = p[x] = p[p[x]]; return x; }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        p[a] = b;
        return true;
    }
};

struct Edge { int u, v, w; };

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<Edge> es(m);
    for (auto& e : es) scanf("%d %d %d", &e.u, &e.v, &e.w);
    sort(es.begin(), es.end(), [](const Edge& a, const Edge& b) { return a.w < b.w; });

    DSU dsu(n);
    long long total = 0;
    int used = 0;
    bool unique = true;

    for (int i = 0; i < m; ) {
        int j = i;
        while (j < m && es[j].w == es[i].w) ++j;      // 同权边 [i, j)

        // 组内临时并查集，检测同权边是否成环
        DSU tmp(n);
        for (int k = i; k < j; ++k) {
            int a = dsu.find(es[k].u), b = dsu.find(es[k].v);
            if (a == b) continue;                      // 组外已连通，不参与
            if (!tmp.unite(a, b)) unique = false;      // 组内成环 -> 可以替换
        }
        // 正式合并这一组
        for (int k = i; k < j; ++k) {
            if (dsu.unite(es[k].u, es[k].v)) {
                total += es[k].w;
                ++used;
            }
        }
        i = j;
    }

    if (used != n - 1) {
        int comps = 0;
        for (int i = 1; i <= n; ++i) if (dsu.find(i) == i) ++comps;
        printf("No MST\n%d\n", comps);
        return 0;
    }
    printf("%lld\n%s\n", total, unique ? "Yes" : "No");
    return 0;
}
