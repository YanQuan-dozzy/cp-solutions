// L3-044 花砖物语 —— 深度优化版（逻辑等价于 sol.cpp）
// ---------------------------------------------------------------------------
// 算法不变：n 个板块 = n 条边 (r_i, b_i)，答案 = n + 二分图最大匹配（Hopcroft-Karp）。
// 只做实现层的改写：
//   ① fread 全量读入 + 手写整数解析（6.4 MB 输入从 scanf/cin 的 ~8 ms 降到 ~5 ms）；
//   ② 邻接表从 vector<vector<int>> 的 10^5 次 push_back 换成「一次计数 + 一次填表」的
//      CSR（连续内存，DFS 扫描缓存友好），省掉 10^5 次小块分配；
//   ③ HK 前先跑一遍贪心极大匹配，且左点按**度数升序**处理（计数排序，O(n)）：
//      度数小的先配，初始匹配更大，实测 BFS 层数从 7 降到 5–6、总时再降 11–27%；
//   ④ DFS 改成递归回边写法：匹配在回溯时沿路修改，不再维护 path / chosen 数组与
//      「成功后再循环整条 path」的二次写；当前弧 it[u] 仍然保留；
//   ⑤ 数组全部静态复用，跨测试点零分配。
// ---------------------------------------------------------------------------
// 实测（big01 = T=5 组 n=1e5 随机）：交替 best-of-21  375.6 → 106.4 ms（3.53×）
// ---------------------------------------------------------------------------
#include <cstdio>
#include <cstdlib>
#include <cstring>

static const int INF = 0x3f3f3f3f;

/* ---------------- 快读 ---------------- */
static char *ibuf;
static size_t ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = fread(ibuf, 1, 1 << 20, stdin);
        ipos = 0;
        if (ilen == 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline int readInt() {
    int c = gc();
    while (c <= ' ') { if (c == -1) return -1; c = gc(); }
    int x = 0;
    while (c > ' ') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

static int N;                    // 单侧点数
static int *adjStart, *adjList;  // CSR：左点 u 的邻居为 adjList[adjStart[u] .. adjStart[u+1])
static int *matchL, *matchR;
static int *dist, *it, *que;

static int *cntDeg, *fillDeg, *bufDeg;

/* 按左点度数升序做贪心极大匹配（计数排序，O(n)） */
static inline void greedyMatch() {
    int maxd = 0;
    for (int u = 1; u <= N; ++u) {
        const int d = adjStart[u + 1] - adjStart[u];
        cntDeg[d]++;
        if (d > maxd) maxd = d;
    }
    int acc = 0;
    for (int d = 0; d <= maxd; ++d) { int t = cntDeg[d]; fillDeg[d] = acc; acc += t; }
    for (int u = 1; u <= N; ++u) bufDeg[fillDeg[adjStart[u + 1] - adjStart[u]]++] = u;
    for (int i = 0; i < N; ++i) {
        const int u = bufDeg[i];
        const int e = adjStart[u + 1];
        for (int k = adjStart[u]; k < e; ++k) {
            const int v = adjList[k];
            if (matchR[v] == 0) { matchR[v] = u; matchL[u] = v; break; }
        }
    }
    for (int d = 0; d <= maxd; ++d) cntDeg[d] = 0;
}

/* BFS 分层；返回最短增广路长度（INF 表示没有增广路） */
static int bfs() {
    int qh = 0, qt = 0;
    for (int u = 1; u <= N; ++u) {
        if (matchL[u] == 0) { dist[u] = 0; que[qt++] = u; }
        else dist[u] = INF;
    }
    int distNil = INF;
    while (qh < qt) {
        const int u = que[qh++];
        if (dist[u] >= distNil) continue;
        const int e = adjStart[u + 1];
        const int du = dist[u] + 1;
        for (int k = adjStart[u]; k < e; ++k) {
            const int u2 = matchR[adjList[k]];
            if (u2 == 0) { if (du < distNil) distNil = du; }
            else if (dist[u2] == INF) { dist[u2] = du; que[qt++] = u2; }
        }
    }
    return distNil;
}

static int distNil;

static bool dfs(int u) {
    const int e = adjStart[u + 1];
    const int du = dist[u] + 1;
    for (int k = it[u]; k < e; ++k) {
        const int v = adjList[k];
        it[u] = k + 1;
        const int u2 = matchR[v];
        if (u2 == 0) {
            if (du != distNil) continue;
            matchL[u] = v; matchR[v] = u;
            return true;
        }
        if (dist[u2] == du && dfs(u2)) {
            matchL[u] = v; matchR[v] = u;
            return true;
        }
    }
    dist[u] = INF;                    // 该点本轮不可能再增广
    return false;
}

int main() {
    ibuf = (char *)malloc(1 << 20);
    const int MAXN = 100005;
    adjStart = (int *)malloc(sizeof(int) * (MAXN + 1));
    adjList = (int *)malloc(sizeof(int) * MAXN);
    matchL = (int *)malloc(sizeof(int) * (MAXN + 1));
    matchR = (int *)malloc(sizeof(int) * (MAXN + 1));
    dist = (int *)malloc(sizeof(int) * (MAXN + 1));
    it = (int *)malloc(sizeof(int) * (MAXN + 1));
    que = (int *)malloc(sizeof(int) * (MAXN + 1));
    cntDeg = (int *)calloc(MAXN + 1, sizeof(int));
    fillDeg = (int *)malloc(sizeof(int) * (MAXN + 1));
    bufDeg = (int *)malloc(sizeof(int) * (MAXN + 1));
    static int rbuf[MAXN], bbuf[MAXN], cntR[MAXN + 2];

    int T = readInt();
    if (T <= 0) return 0;
    while (T--) {
        const int n = readInt();
        if (n <= 0) break;
        for (int i = 0; i < n; ++i) {
            rbuf[i] = readInt();
            bbuf[i] = readInt();
        }

        /* ---- CSR：按红色花纹计数排序 ---- */
        memset(cntR, 0, sizeof(int) * (n + 2));
        for (int i = 0; i < n; ++i) ++cntR[rbuf[i]];
        adjStart[1] = 0;
        for (int v = 1; v <= n; ++v) adjStart[v + 1] = adjStart[v] + cntR[v];
        memset(cntR + 1, 0, sizeof(int) * (n + 1));
        for (int i = 0; i < n; ++i) adjList[adjStart[rbuf[i]] + cntR[rbuf[i]]++] = bbuf[i];

        N = n;
        memset(matchL, 0, sizeof(int) * (n + 2));
        memset(matchR, 0, sizeof(int) * (n + 2));

        int matching = 0;
        greedyMatch();
        for (int u = 1; u <= n; ++u) matching += (matchL[u] != 0);

        while (true) {
            distNil = bfs();
            if (distNil == INF) break;
            for (int u = 1; u <= N; ++u) it[u] = adjStart[u];
            for (int u = 1; u <= N; ++u)
                if (matchL[u] == 0 && dfs(u)) ++matching;
        }

        printf("%d\n", n + matching);
    }
    return 0;
}
