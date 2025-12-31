// 蓝桥杯 2024 省赛 C/C++ A 组 F · 零食采购
//
// 题意：树上每个点有一种零食种类 c_i ≤ 20，q 次询问路径 s→t 上不同种类的个数。
// 做法：种类只有 20 种，用一个 20 位掩码表示路径上出现过的种类；倍增（二进制 lifting）时
//   同时维护「从 v 往上 2^k 个点（含 v）的种类掩码」，查询时把 s→lca 与 t→lca 两段掩码或起来，
//   最后 popcount。复杂度 O((n + q) log n)。
#include <bits/stdc++.h>
using namespace std;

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

const int MAXN = 100005;
const int LOG = 18;                        // 2^17 > 1e5

int main() {
    int n = readInt(), q = readInt();
    if (!n) return 0;
    static int c[MAXN];
    for (int i = 1; i <= n; ++i) c[i] = readInt();

    static vector<int> adj[MAXN];
    for (int i = 0; i < n - 1; ++i) {
        int u = readInt(), v = readInt();
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    static int dep[MAXN];
    static int up[LOG][MAXN];
    static int msk[LOG][MAXN];             // 从 v 向上 2^k 个点（含 v）的种类掩码
    // 迭代 BFS 建树
    static int que[MAXN];
    int head = 0, tail = 0;
    que[tail++] = 1;
    dep[1] = 0;
    up[0][1] = 0;
    for (int k = 0; k < LOG; ++k) up[k][0] = 0, msk[k][0] = 0;
    while (head < tail) {
        int u = que[head++];
        for (int v : adj[u]) {
            if (v == up[0][u]) continue;
            up[0][v] = u;
            dep[v] = dep[u] + 1;
            que[tail++] = v;
        }
    }
    for (int v = 1; v <= n; ++v) msk[0][v] = 1 << c[v];
    for (int k = 1; k < LOG; ++k)
        for (int v = 1; v <= n; ++v) {
            up[k][v] = up[k - 1][up[k - 1][v]];
            msk[k][v] = msk[k - 1][v] | msk[k - 1][up[k - 1][v]];
        }

    while (q--) {
        int s = readInt(), t = readInt();
        int mask = 0;
        if (dep[s] < dep[t]) swap(s, t);
        int diff = dep[s] - dep[t];
        for (int k = 0; k < LOG; ++k)
            if (diff >> k & 1) {
                mask |= msk[k][s];
                s = up[k][s];
            }
        if (s == t) {
            mask |= msk[0][s];             // 只剩公共祖先这一段
        } else {
            for (int k = LOG - 1; k >= 0; --k)
                if (up[k][s] != up[k][t]) {
                    mask |= msk[k][s] | msk[k][t];
                    s = up[k][s];
                    t = up[k][t];
                }
            mask |= msk[0][s] | msk[0][t]; // s、t 本身（此时二者为 LCA 的两个不同儿子）
            mask |= msk[0][up[0][s]];      // LCA 本身
        }
        printf("%d\n", __builtin_popcount((unsigned)mask));
    }
    return 0;
}
