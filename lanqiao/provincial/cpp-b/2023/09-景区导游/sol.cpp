// 蓝桥杯 2023 省赛 C/C++ B 组 I · 景区导游
//
// 题意：N 个点的带权树，给定游览顺序 A_1..A_K；对每个 i，求跳过 A_i 后按原顺序访问剩下 K-1 个点的总路程。
// 做法：树上两点距离 d(u,v) = dist[u] + dist[v] - 2 * dist[lca(u,v)]（倍增求 LCA）。
//   记总路程 T = sum d(A_i, A_{i+1})，跳过 A_i 只影响它两侧的两段：
//     T - d(A_{i-1}, A_i) - d(A_i, A_{i+1}) + d(A_{i-1}, A_{i+1})（首尾只减一段）。
//   预处理 O(N log N)，每个询问 O(log N)，总计 O((N + K) log N)。
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;
const int LOG = 17;          // 2^17 = 131072 > 1e5

vector<pair<int, int>> adj[MAXN];
int up[LOG + 1][MAXN], dep[MAXN];
long long dist_[MAXN];

int lca(int u, int v) {
    if (dep[u] < dep[v]) swap(u, v);
    for (int j = LOG; j >= 0; --j)
        if (dep[u] - (1 << j) >= dep[v]) u = up[j][u];
    if (u == v) return u;
    for (int j = LOG; j >= 0; --j)
        if (up[j][u] != up[j][v]) u = up[j][u], v = up[j][v];
    return up[0][u];
}

long long dis(int u, int v) { return dist_[u] + dist_[v] - 2 * dist_[lca(u, v)]; }

int main() {
    int n, k;
    if (scanf("%d %d", &n, &k) != 2) return 0;
    for (int i = 1; i < n; ++i) {
        int u, v, t;
        scanf("%d %d %d", &u, &v, &t);
        adj[u].push_back({v, t});
        adj[v].push_back({u, t});
    }
    // BFS 预处理深度、到根距离、直接父亲（不用递归，避免深链爆栈）
    for (int i = 1; i <= n; ++i) up[0][i] = i;
    vector<char> vis(n + 1, 0);
    queue<int> q;
    q.push(1);
    vis[1] = 1;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (auto [v, w] : adj[u]) {
            if (vis[v]) continue;
            vis[v] = 1;
            dep[v] = dep[u] + 1;
            dist_[v] = dist_[u] + w;
            up[0][v] = u;
            q.push(v);
        }
    }
    for (int j = 1; j <= LOG; ++j)
        for (int i = 1; i <= n; ++i) up[j][i] = up[j - 1][up[j - 1][i]];

    vector<int> A(k);
    for (int i = 0; i < k; ++i) scanf("%d", &A[i]);

    long long total = 0;
    for (int i = 0; i + 1 < k; ++i) total += dis(A[i], A[i + 1]);

    for (int i = 0; i < k; ++i) {
        long long ans = total;
        if (i > 0) ans -= dis(A[i - 1], A[i]);
        if (i + 1 < k) ans -= dis(A[i], A[i + 1]);
        if (i > 0 && i + 1 < k) ans += dis(A[i - 1], A[i + 1]);
        printf("%lld%c", ans, i + 1 == k ? '\n' : ' ');
    }
    return 0;
}
