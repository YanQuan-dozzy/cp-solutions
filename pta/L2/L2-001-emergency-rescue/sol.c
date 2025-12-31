/* L2-001 紧急救援：Dijkstra + 手写小顶堆，统计最短路条数与最大救援队 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXN 505

static int *head, *nxt, *to, *wt;
static int ecnt;

static long long dist_[MAXN];
static long long ways[MAXN];
static int teamSum[MAXN];
static int pre[MAXN];

typedef struct {
    long long d;
    int u;
} Item;

static Item *heap;
static int hn;

static int lessItem(const Item *a, const Item *b) {
    if (a->d != b->d) return a->d < b->d;
    return a->u < b->u;
}

static void push(long long d, int u) {
    int i = ++hn;
    heap[i].d = d;
    heap[i].u = u;
    while (i > 1 && lessItem(&heap[i], &heap[i / 2])) {
        Item t = heap[i];
        heap[i] = heap[i / 2];
        heap[i / 2] = t;
        i /= 2;
    }
}

static Item pop(void) {
    Item res = heap[1];
    heap[1] = heap[hn--];
    int i = 1;
    for (;;) {
        int l = i * 2, r = l + 1, m = i;
        if (l <= hn && lessItem(&heap[l], &heap[m])) m = l;
        if (r <= hn && lessItem(&heap[r], &heap[m])) m = r;
        if (m == i) break;
        Item t = heap[i];
        heap[i] = heap[m];
        heap[m] = t;
        i = m;
    }
    return res;
}

int main(void) {
    int n, m, s, d;
    if (scanf("%d %d %d %d", &n, &m, &s, &d) != 4) return 0;

    static int teams[MAXN];
    for (int i = 0; i < n; ++i) scanf("%d", &teams[i]);

    head = (int *)malloc(sizeof(int) * (size_t)n);
    nxt = (int *)malloc(sizeof(int) * (size_t)(2 * m + 1));
    to = (int *)malloc(sizeof(int) * (size_t)(2 * m + 1));
    wt = (int *)malloc(sizeof(int) * (size_t)(2 * m + 1));
    heap = (Item *)malloc(sizeof(Item) * (size_t)(2 * m + n + 1));

    for (int i = 0; i < n; ++i) head[i] = -1;
    ecnt = 0;
    for (int i = 0; i < m; ++i) {
        int u, v, w;
        scanf("%d %d %d", &u, &v, &w);
        to[ecnt] = v; wt[ecnt] = w; nxt[ecnt] = head[u]; head[u] = ecnt++;
        to[ecnt] = u; wt[ecnt] = w; nxt[ecnt] = head[v]; head[v] = ecnt++;
    }

    const long long INF = (long long)1e18;
    for (int i = 0; i < n; ++i) {
        dist_[i] = INF;
        ways[i] = 0;
        teamSum[i] = 0;
        pre[i] = -1;
    }

    dist_[s] = 0;
    ways[s] = 1;
    teamSum[s] = teams[s];
    hn = 0;
    push(0, s);

    while (hn > 0) {
        Item cur = pop();
        int u = cur.u;
        if (cur.d != dist_[u]) continue;
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            long long nd = cur.d + wt[e];
            if (nd < dist_[v]) {
                dist_[v] = nd;
                ways[v] = ways[u];
                teamSum[v] = teamSum[u] + teams[v];
                pre[v] = u;
                push(nd, v);
            } else if (nd == dist_[v]) {
                ways[v] += ways[u];
                if (teamSum[u] + teams[v] > teamSum[v]) {
                    teamSum[v] = teamSum[u] + teams[v];
                    pre[v] = u;
                }
            }
        }
    }

    printf("%lld %d\n", ways[d], teamSum[d]);

    int path[MAXN], pc = 0;
    for (int cur = d; cur != -1; cur = pre[cur]) path[pc++] = cur;
    for (int i = pc - 1; i >= 0; --i) {
        if (i != pc - 1) putchar(' ');
        printf("%d", path[i]);
    }
    putchar('\n');
    return 0;
}
