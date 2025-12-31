#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<vector<int>> adj(n);
    vector<pair<int,int>> edges(m);
    for (int i = 0; i < m; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        edges[i] = {a, b};
    }
    int k;
    scanf("%d", &k);
    vector<int> q(k);
    for (int i = 0; i < k; ++i) scanf("%d", &q[i]);

    vector<char> dead(n, 0);
    auto countComps = [&]() -> int {
        vector<char> vis(n, 0);
        int comps = 0;
        for (int s = 0; s < n; ++s) {
            if (dead[s] || vis[s]) continue;
            ++comps;
            // BFS
            queue<int> qu;
            qu.push(s);
            vis[s] = 1;
            while (!qu.empty()) {
                int u = qu.front(); qu.pop();
                // 邻接表按需构建（N 很小，直接扫边）
                for (auto& e : edges) {
                    int v = -1;
                    if (e.first == u) v = e.second;
                    else if (e.second == u) v = e.first;
                    if (v >= 0 && !dead[v] && !vis[v]) {
                        vis[v] = 1;
                        qu.push(v);
                    }
                }
            }
        }
        return comps;
    };

    int prev = countComps();
    int alive = n;
    for (int i = 0; i < k; ++i) {
        int c = q[i];
        dead[c] = 1;
        --alive;
        int now = countComps();
        if (now > prev) printf("Red Alert: City %d is lost!\n", c);
        else printf("City %d is lost.\n", c);
        prev = now;
        if (alive == 0) printf("Game Over.\n");
    }
    return 0;
}
