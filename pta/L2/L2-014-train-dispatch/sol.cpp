#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    set<int> tracks;

    for (int i = 0; i < N; ++i) {
        int x;
        cin >> x;

        auto it = tracks.lower_bound(x);
        if (it != tracks.end()) tracks.erase(it);
        tracks.insert(x);
    }

    cout << tracks.size() << '\n';
    return 0;
}
