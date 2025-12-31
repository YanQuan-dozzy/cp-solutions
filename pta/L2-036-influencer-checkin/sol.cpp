#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    const ll INF = (ll)4e18;
    vector<vector<ll>> cost(N + 1, vector<ll>(N + 1, INF));
    for (int i = 0; i < M; ++i) {
        int u, v, c;
        scanf("%d %d %d", &u, &v, &c);
        if (c < cost[u][v]) { cost[u][v] = c; cost[v][u] = c; }
    }
    int K;
    scanf("%d", &K);
    int validCnt = 0, bestIdx = -1;
    ll bestCost = INF;
    for (int idx = 1; idx <= K; ++idx) {
        int n;
        scanf("%d", &n);
        vector<int> v(n);
        for (int i = 0; i < n; ++i) scanf("%d", &v[i]);

        bool ok = (n == N);
        if (ok) {
            vector<char> seen(N + 1, 0);
            for (int x : v) {
                if (x < 1 || x > N || seen[x]) { ok = false; break; }
                seen[x] = 1;
            }
        }
        ll sum = 0;
        if (ok) {
            int prev = 0;
            for (int i = 0; i < n && ok; ++i) {
                if (cost[prev][v[i]] == INF) { ok = false; break; }
                sum += cost[prev][v[i]];
                prev = v[i];
            }
            if (ok) {
                if (cost[prev][0] == INF) ok = false;
                else sum += cost[prev][0];
            }
        }
        if (ok) {
            ++validCnt;
            if (sum < bestCost) { bestCost = sum; bestIdx = idx; }
        }
    }
    printf("%d\n", validCnt);
    printf("%d %lld\n", bestIdx, bestCost);
    return 0;
}
