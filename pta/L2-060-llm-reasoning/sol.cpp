#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    vector<vector<pair<int,int>>> adj(n + 1);   // (概率, 目标)
    for (int i = 0; i < m; ++i) {
        int u, v, p;
        scanf("%d %d %d", &u, &v, &p);
        adj[u].push_back({p, v});
    }

    // 概率降序；概率并列时编号升序
    for (int u = 1; u <= n; ++u) {
        sort(adj[u].begin(), adj[u].end(),
             [](const pair<int,int>& a, const pair<int,int>& b) {
                 if (a.first != b.first) return a.first > b.first;
                 return a.second < b.second;
             });
    }

    int K;
    scanf("%d", &K);

    vector<int> visited(n + 1, 0);
    int stamp = 0;

    for (int q = 0; q < K; ++q) {
        int root;
        scanf("%d", &root);

        ++stamp;
        vector<int> path;
        int cur = root;
        visited[cur] = stamp;
        path.push_back(cur);

        while (true) {
            int nxt = -1;
            for (const auto& e : adj[cur]) {        // 已排序，首个未访问即最优
                if (visited[e.second] != stamp) {
                    nxt = e.second;
                    break;
                }
            }
            if (nxt == -1) break;                   // 无新子想法，结束

            visited[nxt] = stamp;
            path.push_back(nxt);
            cur = nxt;
        }

        for (size_t i = 0; i < path.size(); ++i) {
            if (i) printf("->");
            printf("%d", path[i]);
        }
        printf("\n");
    }
    return 0;
}
