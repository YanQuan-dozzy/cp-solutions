// 蓝桥杯 2025 省赛 C/C++ A 组 · H · 扫地机器人
// 题意：n 个点 n 条边的连通无向简单图（恰有一个环，即基环树）。结点有标记 t_i∈{0,1}。
//       从任意结点出发走一条「边不重复」的路径（迹），问最多能经过多少个标记为 1 的结点。
// 做法：先剥叶子求出唯一的环，把环上每个点当作其挂着的树的根，做树上 DP：
//       down[v] = t_v + max(0, max down[child])  —— 从 v 向下走一条链能拿到的最多标记数。
//       一条迹的形态只有三种：
//       (1) 完全不碰环边：就是某棵树内的简单路径，即带点权的「树直径」；
//       (2) 用环上一段真弧 u→w，两端各挂一条向下的链；
//       (3) 绕整个环一圈，再在某个环点挂一条「过该点的树内路径」。
//       于是答案 = max( 树直径, max_弧( (down[u]-t_u) + (down[w]-t_w) + 弧上标记和 ),
//                       环上标记总数 + max_c(过 c 的树内路径标记数 - t_c) )。
//       第 (2) 种把环复制一遍做前缀和，(down[u]-P[u]) 用单调队列滑窗取最大，O(k)。
// 复杂度：O(n)
#include <bits/stdc++.h>
using namespace std;

static char ibuf[1 << 16];
static int ilen = 0, ipos = 0;
static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, 1 << 16, stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}
static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) return -1;
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

const int MAXN = 500005;
int N;
int head_[MAXN], nxt[2 * MAXN], too[2 * MAXN], ecnt = 0;
int w[MAXN], deg[MAXN];
char inCyc[MAXN];
int par[MAXN];
int downv[MAXN], best1[MAXN], best2[MAXN];
int ordv[MAXN], ocnt = 0;
int stk[MAXN];
int dq[2 * MAXN];

static inline void addEdge(int u, int v) {
    too[++ecnt] = v; nxt[ecnt] = head_[u]; head_[u] = ecnt;
}

int main() {
    N = readInt();
    if (N < 1) return 0;
    for (int i = 1; i <= N; ++i) w[i] = readInt();
    for (int i = 1; i <= N; ++i) {
        int u = readInt(), v = readInt();
        addEdge(u, v); addEdge(v, u);
        ++deg[u]; ++deg[v];
    }
    if (N < 3) {                    // 简单图下不会出现，保险起见输出标记数
        int s = 0;
        for (int i = 1; i <= N; ++i) s += w[i];
        printf("%d\n", s);
        return 0;
    }

    // ---- 1. 拓扑剥叶子，求出唯一的环 ----
    for (int i = 1; i <= N; ++i) inCyc[i] = 1;
    int qh = 0, qt = 0;
    for (int i = 1; i <= N; ++i)
        if (deg[i] == 1) stk[qt++] = i;
    while (qh < qt) {
        int v = stk[qh++];
        inCyc[v] = 0;
        for (int e = head_[v]; e; e = nxt[e]) {
            int u = too[e];
            if (!inCyc[u]) continue;
            if (--deg[u] == 1) stk[qt++] = u;
        }
    }

    // ---- 2. 沿环走一圈，得到环上顺序 ----
    static int cyc[MAXN];
    int K = 0;
    int start = 1;
    for (int i = 1; i <= N; ++i)
        if (inCyc[i]) { start = i; break; }
    {
        cyc[K++] = start;
        int prev = start, cur = -1;
        for (int e = head_[start]; e; e = nxt[e])
            if (inCyc[too[e]]) { cur = too[e]; break; }
        while (cur != start && cur != -1) {
            cyc[K++] = cur;
            int nx = -1;
            for (int e = head_[cur]; e; e = nxt[e]) {
                int u = too[e];
                if (inCyc[u] && u != prev) { nx = u; break; }
            }
            prev = cur; cur = nx;
        }
    }

    // ---- 3. 从环上各点向下 DFS，得到后序，做树上 DP ----
    for (int i = 1; i <= N; ++i) par[i] = -1;
    int top = 0;
    for (int i = 0; i < K; ++i) {
        int c = cyc[i];
        par[c] = 0;                 // 0 表示环上根
        ordv[ocnt++] = c;
        stk[top++] = c;
    }
    while (top > 0) {
        int v = stk[--top];
        for (int e = head_[v]; e; e = nxt[e]) {
            int u = too[e];
            if (par[u] != -1) continue;
            par[u] = v;
            ordv[ocnt++] = u;
            stk[top++] = u;
        }
    }

    int ansInTree = 0;
    for (int i = ocnt - 1; i >= 0; --i) {
        int v = ordv[i];
        downv[v] = w[v] + best1[v];
        int cand = w[v] + best1[v] + best2[v];   // 过 v 的树内路径
        if (cand > ansInTree) ansInTree = cand;
        if (inCyc[v]) continue;
        int p = par[v];
        if (downv[v] > best1[p]) { best2[p] = best1[p]; best1[p] = downv[v]; }
        else if (downv[v] > best2[p]) { best2[p] = downv[v]; }
    }

    // ---- 4. 环上标记总数 & 绕整圈的情形 ----
    long long cycTotal = 0;
    for (int i = 0; i < K; ++i) cycTotal += w[cyc[i]];
    int bestThrough = 0;            // max(过 c 的树内路径 - w[c])
    for (int i = 0; i < K; ++i) {
        int c = cyc[i];
        int th = best1[c] + best2[c];   // = through[c] - w[c]
        if (th > bestThrough) bestThrough = th;
    }
    long long ans = max((long long)ansInTree, cycTotal + bestThrough);

    // ---- 5. 环上一段真弧 + 两端各挂一条链（环复制一遍 + 前缀和 + 单调队列）----
    int M = 2 * K;
    vector<long long> P(M + 1, 0);
    for (int i = 0; i < M; ++i) P[i + 1] = P[i] + w[cyc[i % K]];
    int dh = 0, dt = 0;
    for (int wi = 1; wi <= M - 1; ++wi) {
        int u = wi - 1;
        long long vu = (long long)(downv[cyc[u % K]] - w[cyc[u % K]]) - P[u];
        while (dt > dh) {
            int ub = dq[dt - 1];
            long long vb = (long long)(downv[cyc[ub % K]] - w[cyc[ub % K]]) - P[ub];
            if (vb <= vu) --dt; else break;
        }
        dq[dt++] = u;
        int lowLim = wi - (K - 1);
        while (dt > dh && dq[dh] < lowLim) ++dh;
        if (dt > dh) {
            int ub = dq[dh];
            long long val = (long long)(downv[cyc[ub % K]] - w[cyc[ub % K]]) - P[ub]
                          + (long long)(downv[cyc[wi % K]] - w[cyc[wi % K]]) + P[wi + 1];
            if (val > ans) ans = val;
        }
    }

    printf("%lld\n", ans);
    return 0;
}
