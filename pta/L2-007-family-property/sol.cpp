#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> parent;

    DSU(int n) : parent(n) {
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

struct Family {
    int minId;
    int people;
    long long houses;
    long long area;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    const int MAX_ID = 10000;
    DSU dsu(MAX_ID);
    vector<char> present(MAX_ID, 0);
    vector<long long> houses(MAX_ID, 0), area(MAX_ID, 0);

    for (int i = 0; i < N; ++i) {
        int id, father, mother, k;
        cin >> id >> father >> mother >> k;
        present[id] = 1;

        if (father != -1) {
            present[father] = 1;
            dsu.unite(id, father);
        }
        if (mother != -1) {
            present[mother] = 1;
            dsu.unite(id, mother);
        }

        for (int j = 0; j < k; ++j) {
            int child;
            cin >> child;
            present[child] = 1;
            dsu.unite(id, child);
        }

        int h;
        long long a;
        cin >> h >> a;
        houses[id] = h;
        area[id] = a;
    }

    vector<int> people(MAX_ID, 0), minId(MAX_ID, MAX_ID);
    vector<long long> totalHouses(MAX_ID, 0), totalArea(MAX_ID, 0);

    for (int id = 0; id < MAX_ID; ++id) {
        if (!present[id]) continue;
        int root = dsu.find(id);
        ++people[root];
        totalHouses[root] += houses[id];
        totalArea[root] += area[id];
        minId[root] = min(minId[root], id);
    }

    vector<Family> families;
    for (int root = 0; root < MAX_ID; ++root) {
        if (people[root] == 0) continue;
        families.push_back({minId[root], people[root], totalHouses[root], totalArea[root]});
    }

    sort(families.begin(), families.end(), [](const Family& a, const Family& b) {
        long long lhs = a.area * b.people;
        long long rhs = b.area * a.people;
        if (lhs != rhs) return lhs > rhs;
        return a.minId < b.minId;
    });

    cout << families.size() << '\n';
    for (const auto& f : families) {
        cout << setfill('0') << setw(4) << f.minId
             << setfill(' ') << ' '
             << f.people << ' '
             << fixed << setprecision(3)
             << 1.0 * f.houses / f.people << ' '
             << 1.0 * f.area / f.people << '\n';
    }

    return 0;
}
