#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<int> par(n + 1);
    int root = 1;
    for (int i = 1; i <= n; ++i) {
        scanf("%d", &par[i]);
        if (par[i] == -1) root = i;
    }

    vector<int> depth(n + 1, -1);
    depth[root] = 0;
    for (int i = 1; i <= n; ++i) {
        if (depth[i] >= 0) continue;
        vector<int> path;
        int u = i;
        while (u != -1 && depth[u] < 0) { path.push_back(u); u = par[u]; }
        int d = (u == -1 ? -1 : depth[u]);
        for (int k = (int)path.size() - 1; k >= 0; --k) depth[path[k]] = ++d;
    }

    vector<char> covered(n + 1, 0);
    covered[root] = 1;
    long long edges = 0;
    int mx = 0;
    for (int q = 0; q < m; ++q) {
        int x;
        scanf("%d", &x);
        mx = max(mx, depth[x]);
        while (x != -1 && !covered[x]) {
            covered[x] = 1;
            ++edges;
            x = par[x];
        }
        printf("%lld\n", 2 * edges - mx);
    }
    return 0;
}
