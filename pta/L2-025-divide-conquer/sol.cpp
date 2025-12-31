#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<pair<int,int>> edges(m);
    for (int i = 0; i < m; ++i) scanf("%d %d", &edges[i].first, &edges[i].second);
    int k;
    scanf("%d", &k);
    vector<char> dead(n + 1, 0);
    while (k--) {
        int np;
        scanf("%d", &np);
        vector<int> cities(np);
        for (int i = 0; i < np; ++i) { scanf("%d", &cities[i]); dead[cities[i]] = 1; }
        bool ok = true;
        for (auto& e : edges)
            if (!dead[e.first] && !dead[e.second]) { ok = false; break; }
        puts(ok ? "YES" : "NO");
        for (int c : cities) dead[c] = 0;
    }
    return 0;
}
