// 蓝桥杯 2024 省赛 C/C++ A 组 C · 团建
//
// 题意：两棵有根树（根都是 1），各自从根走到某个叶结点得到一条权值序列，求两个序列的最长公共前缀。
// 做法：同时在两棵树上从根往下走——当前匹配到 (u, v) 时，u 的每个儿子只能匹配 v 的儿子中权值相同的那一个
//   （题面保证同一结点的儿子权值互不相同，所以匹配唯一）。把每棵树的儿子按权值排好序，二分查找即可。
//   每个 (u,v) 配对至多出现一次（u 只有唯一的父亲），复杂度 O((n + m) log(n + m))。
#include <bits/stdc++.h>
using namespace std;

// fread 快速读入（输入最多 4e5 个整数，scanf 在部分环境下偏慢）
static char buf[1 << 20];
static int bpos = 0, blen = 0;
static inline int gc() {
    if (bpos == blen) { blen = (int)fread(buf, 1, sizeof(buf), stdin); bpos = 0; if (blen <= 0) return 0; }
    return buf[bpos++];
}
static inline int readInt() {
    int c = gc(), x = 0;
    while (c < '0' || c > '9') { if (!c) return 0; c = gc(); }
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}


// 有根树：儿子按权值升序存在一段连续区间 [st[u], st[u+1]) 里
struct Tree {
    int n;
    vector<int> val;                 // 结点权值（1-indexed）
    vector<int> st;                  // 儿子区间起点
    vector<pair<int, int>> ch;       // (儿子权值, 儿子编号)

    void build(int n_, const vector<int>& w, vector<int>& U, vector<int>& V) {
        n = n_;
        val = w;
        int m = n - 1;
        vector<int> deg(n + 2, 0);
        for (int i = 0; i < m; ++i) { ++deg[U[i]]; ++deg[V[i]]; }
        vector<int> off(n + 2, 0);
        for (int i = 1; i <= n; ++i) off[i + 1] = off[i] + deg[i];
        vector<int> adj(2 * m), ptr(off);
        for (int i = 0; i < m; ++i) {
            adj[ptr[U[i]]++] = V[i];
            adj[ptr[V[i]]++] = U[i];
        }
        // 迭代 BFS 从 1 定根
        vector<int> par(n + 1, 0), que(n);
        par[1] = 0;
        int head = 0, tail = 0;
        que[tail++] = 1;
        while (head < tail) {
            int u = que[head++];
            for (int i = off[u]; i < off[u + 1]; ++i) {
                int v = adj[i];
                if (v == par[u]) continue;
                par[v] = u;
                que[tail++] = v;
            }
        }
        vector<int> cnt(n + 2, 0);
        for (int v = 2; v <= n; ++v) ++cnt[par[v]];
        st.assign(n + 2, 0);
        for (int u = 1; u <= n; ++u) st[u + 1] = st[u] + cnt[u];
        ch.assign(max(0, m), {0, 0});
        vector<int> cur(st);
        for (int v = 2; v <= n; ++v) ch[cur[par[v]]++] = {val[v], v};
        for (int u = 1; u <= n; ++u)
            if (cnt[u] > 1) sort(ch.begin() + st[u], ch.begin() + st[u + 1]);
    }

    // 返回 v 的儿子中权值为 w 的那一个，没有则 -1
    int findChild(int v, int w) const {
        auto b = ch.begin() + st[v], e = ch.begin() + st[v + 1];
        auto it = lower_bound(b, e, make_pair(w, -1));
        if (it != e && it->first == w) return it->second;
        return -1;
    }
};

int main() {
    int n = readInt(), m = readInt();
    if (!n) return 0;
    vector<int> c(n + 1), d(m + 1);
    for (int i = 1; i <= n; ++i) c[i] = readInt();
    for (int i = 1; i <= m; ++i) d[i] = readInt();
    vector<int> U(n - 1), V(n - 1), P(m - 1), Q(m - 1);
    for (int i = 0; i < n - 1; ++i) { U[i] = readInt(); V[i] = readInt(); }
    for (int i = 0; i < m - 1; ++i) { P[i] = readInt(); Q[i] = readInt(); }

    Tree t1, t2;
    t1.build(n, c, U, V);
    t2.build(m, d, P, Q);

    int ans = 0;
    if (c[1] == d[1]) {
        vector<array<int, 3>> stk;          // (第一棵树的结点, 第二棵树的结点, 已匹配长度)
        stk.reserve(1024);
        stk.push_back({1, 1, 1});
        while (!stk.empty()) {
            auto [u, v, dep] = stk.back();
            stk.pop_back();
            ans = max(ans, dep);
            for (int i = t1.st[u]; i < t1.st[u + 1]; ++i) {
                int v2 = t2.findChild(v, t1.ch[i].first);
                if (v2 != -1) stk.push_back({t1.ch[i].second, v2, dep + 1});
            }
        }
    }
    printf("%d\n", ans);
    return 0;
}
