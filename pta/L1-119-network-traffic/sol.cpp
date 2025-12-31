#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (!(cin >> n)) return 0;
    vector<long long> a(n);
    long long sum = 0, mx = LLONG_MIN, mn = LLONG_MAX;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        sum += a[i];
        mx = max(mx, a[i]);
        mn = min(mn, a[i]);
    }
    long long avg = sum / n;
    cout << mx << ' ' << mn << ' ' << avg << '\n';
    double avgd = (double)sum / n;
    vector<int> hits;
    for (int i = 0; i < n; ++i)
        if ((double)a[i] > 2.9 * avgd) hits.push_back(i + 1);
    if (hits.empty()) cout << "Normal\n";
    else {
        for (size_t i = 0; i < hits.size(); ++i) {
            if (i) cout << ' ';
            cout << hits[i];
        }
        cout << '\n';
    }
    return 0;
}
