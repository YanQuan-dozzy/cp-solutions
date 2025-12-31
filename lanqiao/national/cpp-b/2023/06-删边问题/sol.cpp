// 删边问题（17108）
// 删掉一条边，让剩下的两棵子树权值和的差值最小，输出这个最小差值。
// 只有桥（割边）才值得删：删桥后图恰好裂成两块。
// 做法：Tarjan 求 dfn/low，顺带维护子树权值和；若 low[v] > dfn[u] 则 (u,v) 是桥，
//       两块的和分别是 a[v] 与 sum-a[v]，差值 |sum-2a[v]|。
// 图不连通时（从 1 出发搜不全）只能整体对半分，答案 |sum-2a[1]|；没有桥输出 -1。
// 复杂度：O(n + m)
#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 200005;

int n, m;
long long weight[MAXN];          // 点权 / 子树权值和
int dfn[MAXN], low[MAXN], timer;
int head[MAXN], nxt[MAXN * 2], to[MAXN * 2], ecnt = 1;   // 边从 2 开始编号，反向边是 i^1
long long total, best = LLONG_MAX;
bool hasBridge = false;

static inline void addEdge(int u, int v) {
    to[++ecnt] = v;
    nxt[ecnt] = head[u];
    head[u] = ecnt;
}

void tarjan(int u, int inEdge) {
    dfn[u] = low[u] = ++timer;
    for (int id = head[u]; id; id = nxt[id]) {
        int v = to[id];
        if (!dfn[v]) {
            tarjan(v, id);
            weight[u] += weight[v];                 // 合并子树
            low[u] = min(low[u], low[v]);
            if (low[v] > dfn[u]) {                  // (u,v) 是桥
                hasBridge = true;
                best = min(best, llabs(total - 2 * weight[v]));
            }
        } else if (id != (inEdge ^ 1)) {            // 不用父边回头，但要走重边
            low[u] = min(low[u], dfn[v]);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    for (int i = 1; i <= n; ++i) {
        cin >> weight[i];
        total += weight[i];
    }
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        addEdge(u, v);
        addEdge(v, u);
    }

    tarjan(1, 0);
    if (weight[1] != total) cout << total - 2 * weight[1] << '\n';
    else if (hasBridge) cout << best << '\n';
    else cout << -1 << '\n';
    return 0;
}
