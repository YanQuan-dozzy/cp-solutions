#include <bits/stdc++.h>
using namespace std;

struct Edge { int u, v, fee; string center; };

struct DSU {
    vector<int> p;
    explicit DSU(int n) : p(n) { iota(p.begin(), p.end(), 0); }
    int find(int x) { while (p[x] != x) x = p[x] = p[p[x]]; return x; }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        p[a] = b;
        return true;
    }
};

int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    vector<Edge> es(M);
    char buf[8];
    for (auto& e : es) {
        scanf("%d %d %s %d", &e.u, &e.v, buf, &e.fee);
        e.center = buf;
    }
    sort(es.begin(), es.end(), [](const Edge& a, const Edge& b) {
        if (a.fee != b.fee) return a.fee < b.fee;
        return a.center < b.center;
    });

    DSU dsu(N);
    set<string> used;
    vector<int> picked;
    long long total = 0;

    for (int i = 0; i < M; ) {
        int j = i;
        while (j < M && es[j].fee == es[i].fee) ++j;      // 同费用的一组

        // 第一轮：优先用「已经收集过」的中心（不增加中心数量）
        for (int k = i; k < j; ++k) {
            if (!used.count(es[k].center)) continue;
            if (dsu.unite(es[k].u, es[k].v)) { picked.push_back(k); total += es[k].fee; }
        }
        // 第二轮：再考虑新中心
        for (int k = i; k < j; ++k) {
            if (used.count(es[k].center)) continue;
            if (dsu.unite(es[k].u, es[k].v)) {
                picked.push_back(k);
                total += es[k].fee;
                used.insert(es[k].center);
            }
        }
        i = j;
    }

    // 输出：按中心名字典序、同中心按费用升序
    sort(picked.begin(), picked.end(), [&](int a, int b) {
        if (es[a].center != es[b].center) return es[a].center < es[b].center;
        return es[a].fee < es[b].fee;
    });
    printf("%d %lld\n", (int)used.size(), total);
    for (int idx : picked)
        printf("%d %d %s %d\n", es[idx].u, es[idx].v, es[idx].center.c_str(), es[idx].fee);
    return 0;
}
