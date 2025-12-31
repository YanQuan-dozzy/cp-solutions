#include <bits/stdc++.h>
using namespace std;

/*
 * 思路：城市 A、B 之间能规划往返行程（A 能到 B 且 B 能回到 A）
 *      <=>  A 与 B 属于同一个强连通分量 (SCC)。
 * 用 Tarjan 算法（迭代版，防爆栈）O(N+M) 求出所有 SCC，
 * 之后每个查询 O(1) 判断两点分量编号是否相同。
 */
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
    }

    // ---- 迭代 Tarjan 求 SCC ----
    vector<int> disc(n + 1, 0), low(n + 1, 0), comp(n + 1, 0);
    vector<unsigned> ei(n + 1, 0);   // 每个节点下一条待处理的边下标
    vector<char> onStack(n + 1, 0);
    vector<int> stk;                 // Tarjan 栈
    vector<int> cs;                  // DFS 调用栈
    int timer = 0, cntComp = 0;

    for (int s = 1; s <= n; ++s) {
        if (disc[s]) continue;
        cs.push_back(s);
        disc[s] = low[s] = ++timer;
        stk.push_back(s);
        onStack[s] = 1;
        while (!cs.empty()) {
            int u = cs.back();
            if (ei[u] < adj[u].size()) {          // 还有边未扩展
                int v = adj[u][ei[u]++];
                if (!disc[v]) {                    // 树边：深入
                    disc[v] = low[v] = ++timer;
                    stk.push_back(v);
                    onStack[v] = 1;
                    cs.push_back(v);
                } else if (onStack[v]) {           // 返回边/横叉边
                    low[u] = min(low[u], disc[v]);
                }
            } else {                               // u 完成
                cs.pop_back();
                if (!cs.empty())
                    low[cs.back()] = min(low[cs.back()], low[u]);
                if (low[u] == disc[u]) {           // u 是 SCC 根
                    ++cntComp;
                    while (true) {
                        int w = stk.back(); stk.pop_back();
                        onStack[w] = 0;
                        comp[w] = cntComp;
                        if (w == u) break;
                    }
                }
            }
        }
    }

    // ---- 回答查询 ----
    int k;
    cin >> k;
    string out;
    while (k--) {
        int u, v;
        cin >> u >> v;
        out += (comp[u] == comp[v]) ? "Yes\n" : "No\n";
    }
    cout << out;
    return 0;
}
