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

    int N;
    cin >> N;

    const int MAX_ID = 10000;
    DSU dsu(MAX_ID);
    vector<char> present(MAX_ID + 1, 0);

    for (int i = 0; i < N; ++i) {
        int K;
        cin >> K;

        vector<int> people(K);
        for (int j = 0; j < K; ++j) {
            cin >> people[j];
            present[people[j]] = 1;
        }

        for (int j = 1; j < K; ++j) dsu.unite(people[0], people[j]);
    }

    int totalPeople = 0, tribes = 0;
    for (int i = 1; i <= MAX_ID; ++i) {
        if (!present[i]) continue;
        ++totalPeople;
        if (dsu.find(i) == i) ++tribes;
    }

    cout << totalPeople << ' ' << tribes << '\n';

    int Q;
    cin >> Q;
    while (Q--) {
        int a, b;
        cin >> a >> b;
        cout << (dsu.find(a) == dsu.find(b) ? "Y\n" : "N\n");
    }

    return 0;
}
