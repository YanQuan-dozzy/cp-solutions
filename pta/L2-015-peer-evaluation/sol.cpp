#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, k, M;
    cin >> N >> k >> M;

    vector<double> scores;
    scores.reserve(N);

    for (int i = 0; i < N; ++i) {
        int sum = 0, mx = 0, mn = 100;
        for (int j = 0; j < k; ++j) {
            int x;
            cin >> x;
            sum += x;
            mx = max(mx, x);
            mn = min(mn, x);
        }
        scores.push_back((sum - mx - mn) * 1.0 / (k - 2));
    }

    sort(scores.begin(), scores.end(), greater<double>());
    M = min(M, N);
    scores.resize(M);
    sort(scores.begin(), scores.end());

    cout << fixed << setprecision(3);
    for (int i = 0; i < M; ++i) {
        if (i) cout << ' ';
        cout << scores[i];
    }
    cout << '\n';

    return 0;
}
