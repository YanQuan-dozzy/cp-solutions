// 蓝桥杯 2025 国赛 C/C++ A 组 · E · 树
// 题意：选若干点，任意两点距离 > 2（互不相邻、也不共享相邻点），非空方案数 mod 998244353。
// 树形 DP，节点四种状态（后三种均表示本节点未选中）：
//   S  选中本节点；
//   A  最近的已选祖先为父节点（距离 1）；
//   B  最近的已选祖先为祖父节点（距离 2）；
//   C  最近已选祖先距离 ≥ 3 或不存在，不受约束。
// 转移：S 的子节点只能 A；A 的子节点只能 B；B / C 的子节点可以 S 或 C，
// 但兄弟同时选中距离为 2，故至多一个子节点取 S。
// 复杂度 O(n)；BFS 定父子后逆序 DP，避免递归栈溢出。
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 998244353;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vector<int>> g(n + 1);
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    vector<int> parent(n + 1, 0), order;
    vector<vector<int>> children(n + 1);
    queue<int> q;
    q.push(1);
    parent[1] = -1;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        order.push_back(u);
        for (int v : g[u]) {
            if (v == parent[u]) continue;
            parent[v] = u;
            children[u].push_back(v);
            q.push(v);
        }
    }

    // 0=S, 1=A, 2=B, 3=C
    vector<array<long long, 4>> dp(n + 1);
    for (int idx = n - 1; idx >= 0; --idx) {
        int u = order[idx];
        auto &ch = children[u];
        int m = ch.size();

        long long prodA = 1, prodB = 1;
        for (int v : ch) {
            prodA = prodA * dp[v][1] % MOD;
            prodB = prodB * dp[v][2] % MOD;
        }

        // 子节点取 S/C，至多一个 S：prodC + Σ S_i·∏_{j≠i} C_j
        long long prodC = 1;
        for (int v : ch) prodC = prodC * dp[v][3] % MOD;
        vector<long long> pref(m + 1, 1), suff(m + 2, 1);
        for (int i = 0; i < m; ++i) pref[i + 1] = pref[i] * dp[ch[i]][3] % MOD;
        for (int i = m - 1; i >= 0; --i) suff[i + 1] = suff[i + 2] * dp[ch[i]][3] % MOD;
        long long oneS = 0;
        for (int i = 0; i < m; ++i) {
            long long other = pref[i] * suff[i + 2] % MOD;
            oneS = (oneS + dp[ch[i]][0] * other) % MOD;
        }
        long long combo = (prodC + oneS) % MOD;

        dp[u][0] = prodA;
        dp[u][1] = prodB;
        dp[u][2] = combo;
        dp[u][3] = combo;
    }
    long long ans = (dp[1][0] + dp[1][3] - 1 + MOD) % MOD; // 减去空集
    cout << ans << '\n';
    return 0;
}
