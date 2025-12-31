#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<vector<int>> graph(N);
    for (int i = 0; i < N; ++i) {
        int k;
        cin >> k;
        graph[i].resize(k);
        for (int j = 0; j < k; ++j) {
            cin >> graph[i][j];
            --graph[i][j];
        }
    }

    vector<int> save(101, 0);
    int cur = 0;

    for (int i = 0; i < M; ++i) {
        int op;
        cin >> op;

        if (op == 0) {
            int j;
            cin >> j;
            cur = graph[cur][j - 1];
        } else if (op == 1) {
            int j;
            cin >> j;
            save[j] = cur;
            cout << cur + 1 << '\n';
        } else {
            int j;
            cin >> j;
            cur = save[j];
        }
    }

    cout << cur + 1 << '\n';
    return 0;
}
