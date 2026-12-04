#include <climits>
#include <iostream>
#include <map>
using namespace std;
using ll = long long;

const int N = 2e5 + 10;

ll min_diff = LLONG_MAX;
ll w[N], sum[N], total;
ll dfn[N], low[N], times;
map<int, int> adj[N];
bool has_bridge, has_cycle;

void tarjan(int u, int p) {
    dfn[u] = low[u] = ++times;
    sum[u] = w[u];

    for (auto [v, cnt] : adj[u]) {
        if (v == p) continue;
        if (!dfn[v]) {
            tarjan(v, u);
            low[u] = min(low[u], low[v]);
            sum[u] += sum[v];

            if (cnt == 1 && low[v] > dfn[u]) {
                has_bridge = true;
                ll diff = abs(total - 2 * sum[v]);
                min_diff = min(min_diff, diff);
            }
        } else {
            has_cycle = true;
            low[u] = min(low[u], dfn[v]);
        }
    }
}

int main() {
#ifdef _DEBUG
    freopen("./IO/input", "r", stdin);
#endif
    cin.tie(0)->sync_with_stdio(0);

    int n, m, u, v;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i) {
        cin >> w[i];
        total += w[i];
    }

    for (int i = 1; i <= m; ++i) {
        cin >> u >> v;
        adj[u][v]++;
        adj[v][u]++;
    }

    int cg = 0; // connective graph;
    for (int i = 1; i <= n; ++i) {
        if (dfn[i]) continue;
        tarjan(i, -1);
        cg++;
    }

    if (cg == 2 && has_cycle) {
        cout << abs(total - 2 * sum[1]);
    } else if (cg == 1 && has_bridge) {
        cout << min_diff;
    } else {
        cout << -1;
    }

    return 0;
}
