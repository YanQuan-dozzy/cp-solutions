#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    const ll INF = (ll)4e18;
    vector<vector<ll>> d(n + 1, vector<ll>(n + 1, INF));
    vector<int> gender(n + 1); // 0 female, 1 male
    for (int i = 1; i <= n; ++i) {
        char g;
        int k;
        scanf(" %c %d", &g, &k);
        gender[i] = (g == 'M');
        d[i][i] = 0;
        for (int j = 0; j < k; ++j) {
            int v, w;
            scanf("%d:%d", &v, &w);
            if (w < d[i][v]) d[i][v] = w;
        }
    }
    for (int k = 1; k <= n; ++k)
        for (int i = 1; i <= n; ++i) {
            if (d[i][k] == INF) continue;
            for (int j = 1; j <= n; ++j) {
                if (d[k][j] == INF) continue;
                if (d[i][k] + d[k][j] < d[i][j]) d[i][j] = d[i][k] + d[k][j];
            }
        }

    vector<ll> mx(n + 1, -1);
    for (int x = 1; x <= n; ++x) {
        ll m = 0;
        for (int y = 1; y <= n; ++y) {
            if (gender[y] == gender[x]) continue;
            if (d[y][x] == INF) { m = INF; break; }
            m = max(m, d[y][x]);
        }
        mx[x] = m;
    }

    for (int g = 0; g < 2; ++g) {
        ll best = INF;
        for (int i = 1; i <= n; ++i) if (gender[i] == g) best = min(best, mx[i]);
        bool first = true;
        for (int i = 1; i <= n; ++i) {
            if (gender[i] != g || mx[i] != best) continue;
            if (!first) printf(" ");
            printf("%d", i);
            first = false;
        }
        printf("\n");
    }
    return 0;
}
