#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, k;
    if (scanf("%d %d %d", &n, &m, &k) != 3) return 0;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    while (k--) {
        int s;
        scanf("%d", &s);
        vector<int> dist(n + 1, -1);
        queue<int> q;
        dist[s] = 0;
        q.push(s);
        int mx = 0, ans = 0;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : adj[u]) {
                if (dist[v] != -1) continue;
                dist[v] = dist[u] + 1;
                q.push(v);
                if (dist[v] > mx) { mx = dist[v]; ans = v; }
                else if (dist[v] == mx) ans = min(ans, v);
            }
        }
        printf("%d\n", mx == 0 ? 0 : ans);
    }
    return 0;
}
