#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef long long ll;

#define MAXN 205

static int idmap[26 * 26 * 26];
static char name[MAXN][8];
static int enemy[MAXN];
static int ncnt = 0;

static int code3(const char *s) {
    return ((s[0] - 'A') * 26 + (s[1] - 'A')) * 26 + (s[2] - 'A');
}

static int getId(const char *s) {
    int c = code3(s);
    if (idmap[c] >= 0) return idmap[c];
    int id = ncnt++;
    idmap[c] = id;
    memcpy(name[id], s, 4);
    name[id][3] = 0;
    enemy[id] = 0;
    return id;
}

typedef struct { int to, w, nxt; } Edge;
static Edge *edges;
static int ecnt = 0;
static int *head;
static int headArr[MAXN];

static void addEdge(int u, int v, int w) {
    edges[ecnt].to = v; edges[ecnt].w = w; edges[ecnt].nxt = head[u]; head[u] = ecnt++;
}

typedef struct { ll d; int u; } HE;
static HE *heap;
static int hn = 0;

static void hpush(ll d, int u) {
    int i = hn++;
    heap[i].d = d; heap[i].u = u;
    while (i > 0) {
        int p = (i - 1) >> 1;
        if (heap[p].d <= heap[i].d) break;
        HE t = heap[p]; heap[p] = heap[i]; heap[i] = t;
        i = p;
    }
}

static HE hpop(void) {
    HE r = heap[0];
    heap[0] = heap[--hn];
    int i = 0;
    for (;;) {
        int l = i * 2 + 1, r2 = l + 1, s = i;
        if (l < hn && heap[l].d < heap[s].d) s = l;
        if (r2 < hn && heap[r2].d < heap[s].d) s = r2;
        if (s == i) break;
        HE t = heap[s]; heap[s] = heap[i]; heap[i] = t;
        i = s;
    }
    return r;
}

int main(void) {
    int N, K;
    char start[8], target[8];
    if (scanf("%d %d %7s %7s", &N, &K, start, target) != 4) return 0;

    for (int i = 0; i < 26 * 26 * 26; ++i) idmap[i] = -1;

    int s = getId(start);
    for (int i = 0; i < N - 1; ++i) {
        char city[8];
        int e;
        scanf("%7s %d", city, &e);
        int u = getId(city);
        enemy[u] = e;
    }
    int t = getId(target);

    head = headArr;
    for (int i = 0; i < MAXN; ++i) head[i] = -1;
    edges = (Edge *)malloc(sizeof(Edge) * (size_t)(2 * K + 2));

    for (int i = 0; i < K; ++i) {
        char a[8], b[8];
        int d;
        scanf("%7s %7s %d", a, b, &d);
        int u = getId(a), v = getId(b);
        addEdge(u, v, d);
        addEdge(v, u, d);
    }

    int n = ncnt;
    heap = (HE *)malloc(sizeof(HE) * (size_t)(4 * K + 4 * n + 8));

    const ll INF = (ll)4e18;
    ll *dist = (ll *)malloc(sizeof(ll) * (size_t)n);
    int *ways = (int *)calloc((size_t)n, sizeof(int));
    int *towns = (int *)calloc((size_t)n, sizeof(int));
    int *kill = (int *)calloc((size_t)n, sizeof(int));
    int *pre = (int *)malloc(sizeof(int) * (size_t)n);
    for (int i = 0; i < n; ++i) { dist[i] = INF; pre[i] = -1; }

    hn = 0;
    dist[s] = 0;
    ways[s] = 1;
    hpush(0, s);

    while (hn > 0) {
        HE cur = hpop();
        if (cur.d != dist[cur.u]) continue;
        int u = cur.u;
        for (int e = head[u]; e != -1; e = edges[e].nxt) {
            int v = edges[e].to;
            ll nd = cur.d + edges[e].w;
            if (nd < dist[v]) {
                dist[v] = nd;
                ways[v] = ways[u];
                towns[v] = towns[u] + 1;
                kill[v] = kill[u] + enemy[v];
                pre[v] = u;
                hpush(nd, v);
            } else if (nd == dist[v]) {
                ways[v] += ways[u];
                int nt = towns[u] + 1;
                int nk = kill[u] + enemy[v];
                if (nt > towns[v] || (nt == towns[v] && nk > kill[v])) {
                    towns[v] = nt;
                    kill[v] = nk;
                    pre[v] = u;
                }
            }
        }
    }

    int *path = (int *)malloc(sizeof(int) * (size_t)(n + 1));
    int plen = 0;
    for (int cur = t; cur != -1; cur = pre[cur]) path[plen++] = cur;
    for (int i = 0, j = plen - 1; i < j; ++i, --j) {
        int tmp = path[i]; path[i] = path[j]; path[j] = tmp;
    }

    for (int i = 0; i < plen; ++i) {
        if (i) printf("->");
        printf("%s", name[path[i]]);
    }
    printf("\n");
    printf("%d %lld %d\n", ways[t], dist[t], kill[t]);
    return 0;
}
