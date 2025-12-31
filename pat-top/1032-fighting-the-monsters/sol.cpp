#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct Edge { int u, v, power, weapon, id; };
struct DSU {
    vector<int> p;
    explicit DSU(int n) : p(n) { iota(p.begin(), p.end(), 0); }
    int find(int x) { while (p[x] != x) x = p[x] = p[p[x]]; return x; }
    bool unite(int a, int b) { a = find(a); b = find(b); if (a == b) return false; p[a] = b; return true; }
};

// 最小生成树：先最小化总战力，再在同一棵 MST 下最大化缴获武器总威力。
// 生成树构成拟阵，按 (power 升序, weapon 降序) 贪心即可同时得到这两个目标。
int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    vector<Edge> es(M);
    for (int i = 0; i < M; ++i) {
        scanf("%d %d %d %d", &es[i].u, &es[i].v, &es[i].power, &es[i].weapon);
        es[i].id = i + 1;
    }
    sort(es.begin(), es.end(), [](const Edge& a, const Edge& b) {
        if (a.power != b.power) return a.power < b.power;
        if (a.weapon != b.weapon) return a.weapon > b.weapon;
        return a.id < b.id;
    });

    DSU dsu(N);
    ll sumPower = 0, sumWeapon = 0;
    vector<int> picked;
    for (auto& e : es) {
        if (dsu.unite(e.u, e.v)) {
            sumPower += e.power;
            sumWeapon += e.weapon;
            picked.push_back(e.id);
        }
    }
    sort(picked.begin(), picked.end());
    printf("%lld %lld\n", sumPower, sumWeapon);
    for (size_t i = 0; i < picked.size(); ++i) printf(i ? " %d" : "%d", picked[i]);
    printf("\n");
    return 0;
}
