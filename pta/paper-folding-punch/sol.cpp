#include <bits/stdc++.h>
using namespace std;

using ll = long long;

ll a;
vector<pair<ll, ll>> points;

void expand(int s, ll x, ll y) {
    if (s == 0) {
        points.push_back({x, y});
        return;
    }

    if (s == 1) {
        expand(0, x, y);
        expand(0, 4 * a - x, y);
    } else if (s == 2) {
        expand(1, x, y);
        expand(1, x, 2 * a - y);
    } else {
        expand(2, x, y);
        if (x >= a) {
            expand(2, 2 * a - y, 2 * a - x);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> a >> n;

    points.reserve((size_t)n * 8);

    for (int i = 0; i < n; ++i) {
        int s;
        ll x, y;
        cin >> s >> x >> y;
        expand(s, x, y);
    }

    sort(points.begin(), points.end());
    points.erase(unique(points.begin(), points.end()), points.end());

    cout << points.size() << '\n';
    return 0;
}
