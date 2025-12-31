#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<vector<int>> children(N + 1);
    vector<int> depth(N + 1, 0);
    vector<int> roots;

    for (int i = 1; i <= N; ++i) {
        int parent;
        cin >> parent;
        if (parent == -1) roots.push_back(i);
        else children[parent].push_back(i);
    }

    queue<int> q;
    for (int root : roots) {
        depth[root] = 1;
        q.push(root);
    }

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : children[u]) {
            depth[v] = depth[u] + 1;
            q.push(v);
        }
    }

    int maxDepth = 0;
    for (int i = 1; i <= N; ++i) maxDepth = max(maxDepth, depth[i]);

    cout << maxDepth << '\n';
    bool first = true;
    for (int i = 1; i <= N; ++i) {
        if (depth[i] == maxDepth) {
            if (!first) cout << ' ';
            cout << i;
            first = false;
        }
    }
    cout << '\n';

    return 0;
}
