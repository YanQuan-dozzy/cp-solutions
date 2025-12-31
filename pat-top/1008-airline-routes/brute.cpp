#include <bits/stdc++.h>
using namespace std;

// 暴力对拍：每个查询 (u,v) 用 BFS 判 reachable(u,v) && reachable(v,u)
int n, m;
vector<vector<int>> adj;

bool reach(int s, int t) {
    if (s == t) return true;
    vector<char> vis(n + 1, 0);
    queue<int> q;
    q.push(s); vis[s] = 1;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : adj[u]) {
            if (v == t) return true;
            if (!vis[v]) { vis[v] = 1; q.push(v); }
        }
    }
    return false;
}

int main(int argc, char** argv) {
    FILE* fin = fopen(argv[1], "r");
    if (!fin) { fprintf(stderr, "cannot open input\n"); return 1; }
    fscanf(fin, "%d %d", &n, &m);
    adj.assign(n + 1, {});
    for (int i = 0; i < m; ++i) {
        int u, v; fscanf(fin, "%d %d", &u, &v);
        adj[u].push_back(v);
    }
    int k; fscanf(fin, "%d", &k);
    for (int i = 0; i < k; ++i) {
        int u, v; fscanf(fin, "%d %d", &u, &v);
        bool ok = reach(u, v) && reach(v, u);
        puts(ok ? "Yes" : "No");
    }
    fclose(fin);
    return 0;
}
