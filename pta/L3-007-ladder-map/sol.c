#include <stdio.h>
#include <stdlib.h>

typedef long long ll;

typedef struct { int to, len, tm, nxt; } Edge;
static Edge *edges;
static int ecnt = 0;
static int *head;

static void addEdge(int u, int v, int len, int tm) {
    edges[ecnt].to = v; edges[ecnt].len = len; edges[ecnt].tm = tm;
    edges[ecnt].nxt = head[u]; head[u] = ecnt++;
}

typedef struct { ll d1, d2; int u; } HE;
static HE *heap;
static int hn = 0;

static int hless(const HE *a, const HE *b) {
    if (a->d1 != b->d1) return a->d1 < b->d1;
    return a->d2 < b->d2;
}

static void hpush(ll d1, ll d2, int u) {
    int i = hn++;
    heap[i].d1 = d1; heap[i].d2 = d2; heap[i].u = u;
    while (i > 0) {
        int p = (i - 1) >> 1;
        if (!hless(&heap[i], &heap[p])) break;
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
        if (l < hn && hless(&heap[l], &heap[s])) s = l;
        if (r2 < hn && hless(&heap[r2], &heap[s])) s = r2;
        if (s == i) break;
        HE t = heap[s]; heap[s] = heap[i]; heap[i] = t;
        i = s;
    }
    return r;
}

int main(void) {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    head = (int *)malloc(sizeof(int) * (size_t)n);
    for (int i = 0; i < n; ++i) head[i] = -1;
    edges = (Edge *)malloc(sizeof(Edge) * (size_t)(2 * m + 2));
    heap = (HE *)malloc(sizeof(HE) * (size_t)(4 * m + 4 * n + 8));

    for (int i = 0; i < m; ++i) {
        int u, v, ow, len, tm;
        scanf("%d %d %d %d %d", &u, &v, &ow, &len, &tm);
        addEdge(u, v, len, tm);
        if (!ow) addEdge(v, u, len, tm);
    }
    int st, ed;
    scanf("%d %d", &st, &ed);

    const ll INF = (ll)4e18;
    ll *d1 = (ll *)malloc(sizeof(ll) * (size_t)n);
    ll *d2 = (ll *)malloc(sizeof(ll) * (size_t)n);
    int *prev = (int *)malloc(sizeof(int) * (size_t)n);
    int *pathF = (int *)malloc(sizeof(int) * (size_t)(n + 1));
    int *pathS = (int *)malloc(sizeof(int) * (size_t)(n + 1));
    int nf = 0, ns = 0;
    ll T = 0, D = 0;

    for (int pass = 0; pass < 2; ++pass) {
        int byTime = (pass == 0) ? 1 : 0;
        for (int i = 0; i < n; ++i) { d1[i] = INF; d2[i] = INF; prev[i] = -1; }
        hn = 0;
        d1[st] = 0; d2[st] = 0;
        hpush(0, 0, st);
        while (hn > 0) {
            HE cur = hpop();
            if (cur.d1 != d1[cur.u] || cur.d2 != d2[cur.u]) continue;
            for (int e = head[cur.u]; e != -1; e = edges[e].nxt) {
                int v = edges[e].to;
                ll w1 = byTime ? edges[e].tm : edges[e].len;
                ll w2 = byTime ? edges[e].len : 1;
                ll n1 = cur.d1 + w1, n2 = cur.d2 + w2;
                if (n1 < d1[v] || (n1 == d1[v] && n2 < d2[v])) {
                    d1[v] = n1; d2[v] = n2; prev[v] = cur.u;
                    hpush(n1, n2, v);
                }
            }
        }
        int len = 0;
        for (int v = ed; v != -1; v = prev[v]) {
            if (byTime) pathF[len] = v; else pathS[len] = v;
            ++len;
        }
        if (byTime) { nf = len; T = d1[ed]; } else { ns = len; D = d1[ed]; }
    }

    /* 逆序成从起点到终点 */
    for (int i = 0, j = nf - 1; i < j; ++i, --j) { int t = pathF[i]; pathF[i] = pathF[j]; pathF[j] = t; }
    for (int i = 0, j = ns - 1; i < j; ++i, --j) { int t = pathS[i]; pathS[i] = pathS[j]; pathS[j] = t; }

    int same = (nf == ns);
    if (same) {
        for (int i = 0; i < nf; ++i)
            if (pathF[i] != pathS[i]) { same = 0; break; }
    }

    if (same) {
        printf("Time = %lld; Distance = %lld: ", T, D);
        for (int i = 0; i < nf; ++i) {
            if (i) printf(" => ");
            printf("%d", pathF[i]);
        }
        printf("\n");
    } else {
        printf("Time = %lld: ", T);
        for (int i = 0; i < nf; ++i) {
            if (i) printf(" => ");
            printf("%d", pathF[i]);
        }
        printf("\n");
        printf("Distance = %lld: ", D);
        for (int i = 0; i < ns; ++i) {
            if (i) printf(" => ");
            printf("%d", pathS[i]);
        }
        printf("\n");
    }

    return 0;
}
