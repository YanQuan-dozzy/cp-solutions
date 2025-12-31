#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Dinic 最大流。星球名 3 个大写字母，最多 26^3 = 17576 个节点。 */

#define MAXV 20000
#define MAXE 2005

typedef struct {
    int to;
    long long cap, flow;
    int nxt;                     /* 邻接表链 */
} Edge;

static Edge es[MAXE * 2];
static int head[MAXV];
static int eCnt = 0, vCnt = 0;
static int level[MAXV], iter[MAXV];
static int queue_[MAXV];

static void addEdge(int u, int v, long long c) {
    es[eCnt] = (Edge){v, c, 0, head[u]}; head[u] = eCnt++;
    es[eCnt] = (Edge){u, 0, 0, head[v]}; head[v] = eCnt++;
}

static int nameId[26][26][26];
static int nameUsed[26][26][26];

static int getId(const char* s) {
    int i = s[0] - 'A', j = s[1] - 'A', k = s[2] - 'A';
    if (!nameUsed[i][j][k]) {
        nameUsed[i][j][k] = 1;
        nameId[i][j][k] = vCnt++;
    }
    return nameId[i][j][k];
}

static int bfs(int s, int t) {
    memset(level, -1, sizeof(int) * vCnt);
    int h = 0, tl = 0;
    level[s] = 0;
    queue_[tl++] = s;
    while (h < tl) {
        int u = queue_[h++];
        for (int i = head[u]; i != -1; i = es[i].nxt) {
            Edge* e = &es[i];
            if (e->cap - e->flow > 0 && level[e->to] < 0) {
                level[e->to] = level[u] + 1;
                queue_[tl++] = e->to;
            }
        }
    }
    return level[t] >= 0;
}

static long long dfs(int u, int t, long long f) {
    if (u == t) return f;
    for (int* i = &iter[u]; *i != -1; *i = es[*i].nxt) {
        Edge* e = &es[*i];
        if (e->cap - e->flow > 0 && level[e->to] == level[u] + 1) {
            long long d = dfs(e->to, t, f < e->cap - e->flow ? f : e->cap - e->flow);
            if (d > 0) {
                e->flow += d;
                es[*i ^ 1].flow -= d;
                return d;
            }
        }
    }
    return 0;
}

int main(void) {
    char sbuf[8], tbuf[8];
    int n;
    if (scanf("%s %s %d", sbuf, tbuf, &n) != 3) return 0;
    for (int i = 0; i < MAXV; ++i) head[i] = -1;

    /* 先记录原始边，等所有端点注册完再建图 */
    static char A[MAXE][8], B[MAXE][8];
    static long long C[MAXE];
    for (int i = 0; i < n; ++i) {
        scanf("%s %s %lld", A[i], B[i], &C[i]);
        getId(A[i]);
        getId(B[i]);
    }
    int s = getId(sbuf), t = getId(tbuf);
    /* 注意：sbuf/tbuf 可能在边里没出现过，getId 放最后保证编号一致 */
    for (int i = 0; i < n; ++i)
        addEdge(getId(A[i]), getId(B[i]), C[i]);

    long long flow = 0;
    while (bfs(s, t)) {
        for (int i = 0; i < vCnt; ++i) iter[i] = head[i];
        long long f;
        while ((f = dfs(s, t, (long long)4e18)) > 0) flow += f;
    }
    printf("%lld\n", flow);
    return 0;
}
