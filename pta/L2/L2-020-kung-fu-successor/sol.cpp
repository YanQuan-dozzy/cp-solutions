#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    long double Z, r;
    cin >> N >> Z >> r;

    vector<vector<int>> children(N);
    vector<long long> multiplier(N, 1);

    for (int i = 0; i < N; ++i) {
        int K;
        cin >> K;
        if (K == 0) {
            cin >> multiplier[i];
        } else {
            children[i].resize(K);
            for (int j = 0; j < K; ++j) cin >> children[i][j];
        }
    }

    long double factor = 1.0L - r / 100.0L;
    vector<long double> power(N, 0.0L);
    power[0] = Z;

    queue<int> q;
    q.push(0);
    long double answer = 0.0L;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        if (children[u].empty()) {
            answer += power[u] * multiplier[u];
        } else {
            for (int v : children[u]) {
                power[v] = power[u] * factor;
                q.push(v);
            }
        }
    }

    cout << (long long)answer << '\n';
    return 0;
}
