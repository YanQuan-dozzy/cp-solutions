#include <bits/stdc++.h>
using namespace std;

int main() {
    int v, e, k;
    if (scanf("%d %d %d", &v, &e, &k) != 3) return 0;
    vector<pair<int,int>> edges(e);
    for (int i = 0; i < e; ++i) scanf("%d %d", &edges[i].first, &edges[i].second);
    int n;
    scanf("%d", &n);
    vector<int> col(v + 1);
    while (n--) {
        for (int i = 1; i <= v; ++i) scanf("%d", &col[i]);
        unordered_set<int> used;
        for (int i = 1; i <= v; ++i) used.insert(col[i]);
        bool ok = ((int)used.size() == k);
        if (ok) {
            for (auto& ed : edges) {
                if (col[ed.first] == col[ed.second]) { ok = false; break; }
            }
        }
        puts(ok ? "Yes" : "No");
    }
    return 0;
}
