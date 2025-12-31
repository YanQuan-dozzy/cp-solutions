#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<vector<int>> graph(N + 1);
    vector<int> indegree(N + 1, 0);

    for (int i = 1; i <= N; ++i) {
        int K;
        cin >> K;
        for (int j = 0; j < K; ++j) {
            int v;
            cin >> v;
            graph[i].push_back(v);
            ++indegree[v];
        }
    }

    int root = -1;
    for (int i = 1; i <= N; ++i) {
        if (indegree[i] == 0) {
            root = i;
            break;
        }
    }

    vector<int> dist(N + 1, -1);
    queue<int> q;
    dist[root] = 0;
    q.push(root);

    int answer = root;
    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v : graph[u]) {
            dist[v] = dist[u] + 1;
            if (dist[v] > dist[answer]) answer = v;
            q.push(v);
        }
    }

    cout << answer << '\n';
    return 0;
}
