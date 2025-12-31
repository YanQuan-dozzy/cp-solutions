// 蓝桥杯 2025 国赛 C/C++ A 组 · F · 连锁反应
// 思路：炸弹 i 直接引爆位置落在 [p_i-l_i, p_i+r_i] 内的所有炸弹，链式传播。
// 建可达图：线段树优化建图——炸弹节点指向其引爆区间对应的线段树节点，
// 线段树父节点指向子节点，叶子指向对应炸弹节点。
// Tarjan 缩点后，DAG 中入度为 0 的强连通分量个数即为最少手动引爆数。
// 复杂度 O(n log n)。
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200005;
const int OFF = 4 * MAXN;          // 炸弹节点编号偏移
const int TOT = 5 * MAXN;

int n;
vector<int> adj[TOT];

int P[MAXN], L[MAXN], R[MAXN];

void build(int node, int l, int r) {
    if (l == r) {
        adj[node].push_back(OFF + l);
        return;
    }
    int mid = (l + r) >> 1;
    adj[node].push_back(node << 1);
    adj[node].push_back(node << 1 | 1);
    build(node << 1, l, mid);
    build(node << 1 | 1, mid + 1, r);
}

void addInterval(int node, int l, int r, int ql, int qr, int bomb) {
    if (ql <= l && r <= qr) {
        adj[bomb].push_back(node);
        return;
    }
    int mid = (l + r) >> 1;
    if (ql <= mid) addInterval(node << 1, l, mid, ql, qr, bomb);
    if (qr > mid) addInterval(node << 1 | 1, mid + 1, r, ql, qr, bomb);
}

int dfn[TOT], low[TOT], comp[TOT], stk[TOT], top = 0;
bool onStk[TOT];
int timer = 0, scc = 0;

void tarjan(int u) {
    dfn[u] = low[u] = ++timer;
    stk[++top] = u; onStk[u] = true;
    for (int v : adj[u]) {
        if (!dfn[v]) {
            tarjan(v);
            low[u] = min(low[u], low[v]);
        } else if (onStk[v]) {
            low[u] = min(low[u], dfn[v]);
        }
    }
    if (low[u] == dfn[u]) {
        ++scc;
        while (true) {
            int x = stk[top--]; onStk[x] = false;
            comp[x] = scc;
            if (x == u) break;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    vector<tuple<int,int,int>> bombs(n);
    for (int i = 1; i <= n; ++i) {
        cin >> P[i] >> L[i] >> R[i];
    }
    // 按位置排序
    vector<int> idx(n);
    iota(idx.begin(), idx.end(), 1);
    sort(idx.begin(), idx.end(), [&](int a, int b) { return P[a] < P[b]; });
    vector<int> p(n + 1), l(n + 1), r(n + 1);
    for (int i = 1; i <= n; ++i) {
        p[i] = P[idx[i - 1]];
        l[i] = L[idx[i - 1]];
        r[i] = R[idx[i - 1]];
    }

    build(1, 1, n);
    for (int i = 1; i <= n; ++i) {
        int lo = lower_bound(p.begin() + 1, p.begin() + n + 1, p[i] - l[i]) - p.begin();
        int hi = upper_bound(p.begin() + 1, p.begin() + n + 1, p[i] + r[i]) - p.begin() - 1;
        addInterval(1, 1, n, lo, hi, OFF + i);
    }

    for (int i = 1; i <= n; ++i)
        if (!dfn[OFF + i]) tarjan(OFF + i);

    vector<int> indeg(scc + 1, 0);
    for (int u = 0; u < TOT; ++u) {
        if (!dfn[u]) continue;
        for (int v : adj[u]) {
            if (comp[u] != comp[v]) indeg[comp[v]]++;
        }
    }
    int ans = 0;
    for (int c = 1; c <= scc; ++c) if (indeg[c] == 0) ++ans;
    cout << ans << '\n';
    return 0;
}
