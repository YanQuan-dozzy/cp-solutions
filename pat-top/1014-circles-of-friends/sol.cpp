#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> p;
    explicit DSU(int n) : p(n + 1) { iota(p.begin(), p.end(), 0); }
    int find(int x) { while (p[x] != x) x = p[x] = p[p[x]]; return x; }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        p[a] = b;
        return true;
    }
};

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<vector<int>> g(n + 1);
    DSU dsu(n);
    for (int i = 1; i <= n; ++i) {
        int k;
        scanf("%d", &k);
        for (int j = 0; j < k; ++j) {
            int p;
            scanf("%d", &p);
            g[i].push_back(p);
            g[p].push_back(i);      // 关系对称，双向建边
            dsu.unite(i, p);
        }
    }

    int circles = 0;
    vector<char> isRoot(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        int r = dsu.find(i);
        if (!isRoot[r]) { isRoot[r] = 1; ++circles; }
    }

    // 每个分量内：从每点出发 BFS，取最大偏心距；直径 = 最大跳数 - 1
    vector<int> diam(n + 1, 0);
    vector<int> dist(n + 1, -1);
    queue<int> q;
    int answer = 0;
    for (int s = 1; s <= n; ++s) {
        fill(dist.begin(), dist.end(), -1);
        dist[s] = 0;
        q.push(s);
        int ecc = 0;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            ecc = max(ecc, dist[u]);
            for (int v : g[u]) if (dist[v] < 0) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
        int r = dsu.find(s);
        diam[r] = max(diam[r], max(ecc - 1, 0));   // 单点分量直径按 0 算
    }
    for (int i = 1; i <= n; ++i) answer = max(answer, diam[i]);

    printf("%d %d\n", circles, answer);
    return 0;
}
