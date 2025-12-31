#include <bits/stdc++.h>
using namespace std;

struct Group {
    int count;
    vector<int> seq;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    map<vector<int>, int> mp;

    for (int i = 0; i < N; ++i) {
        vector<int> seq(M);
        for (int j = 0; j < M; ++j) cin >> seq[j];
        ++mp[seq];
    }

    vector<Group> groups;
    for (const auto& [seq, cnt] : mp) groups.push_back({cnt, seq});

    sort(groups.begin(), groups.end(), [](const Group& a, const Group& b) {
        if (a.count != b.count) return a.count > b.count;
        return a.seq < b.seq;
    });

    cout << groups.size() << '\n';
    for (const auto& g : groups) {
        cout << g.count;
        for (int x : g.seq) cout << ' ' << x;
        cout << '\n';
    }

    return 0;
}
