#include <bits/stdc++.h>
using namespace std;

struct Triple {
    int a, b, c;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    const int SHIFT = 1000000;
    const int LIM = 1000000;
    const int SIZE = 2000001;

    static unsigned char has[3][SIZE];
    vector<int> xs[3];

    for (int i = 0; i < n; ++i) {
        int x, y;
        cin >> x >> y;
        int idx = x + SHIFT;
        if (!has[y][idx]) {
            has[y][idx] = 1;
            xs[y].push_back(x);
        }
    }

    if (xs[0].empty() || xs[1].empty() || xs[2].empty()) {
        cout << -1 << '\n';
        return 0;
    }

    for (int i = 0; i < 3; ++i) sort(xs[i].begin(), xs[i].end());

    long long p01 = 1LL * xs[0].size() * xs[1].size();
    long long p12 = 1LL * xs[1].size() * xs[2].size();
    long long p02 = 1LL * xs[0].size() * xs[2].size();
    long long pairs = min({p01, p12, p02});

    vector<Triple> ans;
    ans.reserve(100000);

    auto inRange = [&](int x) { return -LIM <= x && x <= LIM; };

    if (pairs == p01) {
        for (int b : xs[1]) {
            for (int a : xs[0]) {
                int c = 2 * b - a;
                if (inRange(c) && has[2][c + SHIFT]) ans.push_back({a, b, c});
            }
        }
    } else if (pairs == p12) {
        for (int b : xs[1]) {
            for (int c : xs[2]) {
                int a = 2 * b - c;
                if (inRange(a) && has[0][a + SHIFT]) ans.push_back({a, b, c});
            }
        }
    } else {
        for (int a : xs[0]) {
            for (int c : xs[2]) {
                int sum = a + c;
                if ((sum & 1) == 0) {
                    int b = sum / 2;
                    if (inRange(b) && has[1][b + SHIFT]) ans.push_back({a, b, c});
                }
            }
        }
    }

    if (ans.empty()) {
        cout << -1 << '\n';
        return 0;
    }

    sort(ans.begin(), ans.end(), [](const Triple& p, const Triple& q) {
        if (p.b != q.b) return p.b < q.b;
        return p.a < q.a;
    });

    for (const auto& t : ans) {
        cout << '[' << t.a << ", 0] "
             << '[' << t.b << ", 1] "
             << '[' << t.c << ", 2]\n";
    }

    return 0;
}
