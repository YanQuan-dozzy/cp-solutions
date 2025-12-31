// 蓝桥杯 2023 国赛 C/C++ B 组 · J · 逃跑
// 编程：树上每个星球可往父结点走，或跳向根路径上最近的跳板星球；跳跃以概率 p 失败，
//       失败则退到父结点且该跳板失效。求随机选起点到根的期望最短时间，保留两位小数。
// 做法：按根到结点的顺序递推。pp[u] = p^(根到 u 路径上的跳板数)；
//       若父结点是跳板：dp[u]=dp[fa]+1；否则 dp[u]=dp[fa]+pp[u]。
//       期望 = 所有结点 dp 之和 / n。迭代 BFS 递推，避免 1e6 链状树递归爆栈。
// 复杂度 O(n)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    double p;
    cin >> n >> m >> p;

    vector<vector<int>> g(n + 1);
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    vector<char> flag(n + 1, 0);
    for (int i = 0; i < m; ++i) {
        int x;
        cin >> x;
        flag[x] = 1;
    }

    vector<int> parent(n + 1, 0);
    vector<double> dp(n + 1, 0), pp(n + 1, 1.0);
    queue<int> q;
    q.push(1);
    parent[1] = -1;

    double total = 0.0;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        if (u != 1) total += dp[u];

        for (int v : g[u]) {
            if (v == parent[u]) continue;
            parent[v] = u;
            // pp[v] = p^(根到 v 路径上的跳板数)，父结点 u 是跳板则再乘一次 p
            pp[v] = flag[u] ? pp[u] * p : pp[u];
            if (flag[u]) {
                dp[v] = dp[u] + 1.0;
            } else {
                dp[v] = dp[u] + pp[v];
            }
            q.push(v);
        }
    }

    printf("%.2lf\n", total / n);
    return 0;
}
