#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> parent;

    DSU(int n) : parent(n + 1) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] != x) parent[x] = find(parent[x]);
        return parent[x];
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a != b) parent[a] = b;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M, K;
    cin >> N >> M >> K;

    DSU dsu(N);
    vector<vector<bool>> enemy(N + 1, vector<bool>(N + 1, false));

    for (int i = 0; i < M; ++i) {
        int a, b, relation;
        cin >> a >> b >> relation;
        if (relation == 1) dsu.unite(a, b);
        else enemy[a][b] = enemy[b][a] = true;
    }

    while (K--) {
        int a, b;
        cin >> a >> b;

        bool sameFriends = (dsu.find(a) == dsu.find(b));
        bool isEnemy = enemy[a][b];

        if (isEnemy) {
            cout << (sameFriends ? "OK but...\n" : "No way\n");
        } else {
            cout << (sameFriends ? "No problem\n" : "OK\n");
        }
    }

    return 0;
}
