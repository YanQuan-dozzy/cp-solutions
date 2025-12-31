// 逃跑（17112）
// 树上从 1 号点出发，路径上每遇到一个「标记点」就会拖慢速度：
// 设当前路径上已经过 t 个标记点，则走到非标记儿子时这一步的耗时是 p^t，走到标记儿子固定是 1。
// 求所有点到根路径耗时之和的平均值，再 +1 输出（保留两位小数）。
// 做法：一次 DFS 维护 t 与 f[]（根到该点的累计耗时），非递归实现避免 1e6 深链爆栈。
// 复杂度：O(n log n)（pow 的代价）
#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 1000005;
static const int MAXE = 2000005;

int head[MAXN], to[MAXE], nxt[MAXE], ecnt;
static inline void addEdge(int u, int v) {
    to[++ecnt] = v;
    nxt[ecnt] = head[u];
    head[u] = ecnt;
}

int main() {
    int n, m;
    double p;
    if (scanf("%d%d%lf", &n, &m, &p) != 3) return 0;

    for (int i = 1; i < n; ++i) {
        int u, v;
        scanf("%d%d", &u, &v);
        addEdge(u, v);
        addEdge(v, u);
    }

    vector<char> marked(n + 1, 0);
    for (int i = 0; i < m; ++i) {
        int v;
        scanf("%d", &v);
        marked[v] = 1;
    }

    vector<double> f(n + 1, 0.0);          // 根到该点的期望代价
    int onPath = 0;                        // 当前路径上已遇到的标记点数

    // 事件栈：(节点, 父节点, 阶段)  阶段 0 = 进入，1 = 退出
    struct Event { int u, par, phase; };
    vector<Event> st;
    st.reserve(n * 2);
    st.push_back({1, 0, 0});

    while (!st.empty()) {
        Event e = st.back();
        st.pop_back();

        if (e.phase == 1) {                // 离开节点：撤销计数
            if (marked[e.u]) --onPath;
            continue;
        }
        if (marked[e.u]) ++onPath;         // 进入节点：先记账
        st.push_back({e.u, e.par, 1});     // 退出事件压在儿子之后

        for (int id = head[e.u]; id; id = nxt[id]) {
            int v = to[id];
            if (v == e.par) continue;
            f[v] = marked[e.u] ? f[e.u] + 1.0 : f[e.u] + pow(p, onPath);
            st.push_back({v, e.u, 0});
        }
    }

    double total = 0;
    for (int i = 1; i <= n; ++i) total += f[i];
    printf("%.2lf\n", total / n + 1.0);
    return 0;
}
