#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef long long ll;
static const ll INF = (1LL << 62);

static char *ibuf;
static size_t ilen, ipos;

static int read_int(void) {
    while (ipos < ilen && (ibuf[ipos] < '0' || ibuf[ipos] > '9')) ++ipos;
    int x = 0;
    while (ipos < ilen && ibuf[ipos] >= '0' && ibuf[ipos] <= '9') {
        x = x * 10 + (ibuf[ipos] - '0');
        ++ipos;
    }
    return x;
}

/* ---------- 二叉小顶堆（(dist, node)） ---------- */
typedef struct { ll d; int v; } HN;
static HN *heap;
static int hn, hcap;

static void hpush(ll d, int v) {
    if (hn == hcap) {
        hcap *= 2;
        heap = (HN *)realloc(heap, sizeof(HN) * (size_t)hcap);
    }
    int i = hn++;
    heap[i].d = d;
    heap[i].v = v;
    while (i > 0) {
        int p = (i - 1) >> 1;
        if (heap[p].d < heap[i].d || (heap[p].d == heap[i].d && heap[p].v <= heap[i].v)) break;
        HN t = heap[p]; heap[p] = heap[i]; heap[i] = t;
        i = p;
    }
}

static HN hpop(void) {
    HN top = heap[0];
    heap[0] = heap[--hn];
    int i = 0;
    for (;;) {
        int l = 2 * i + 1, r = l + 1, s = i;
        if (l < hn && (heap[l].d < heap[s].d || (heap[l].d == heap[s].d && heap[l].v < heap[s].v))) s = l;
        if (r < hn && (heap[r].d < heap[s].d || (heap[r].d == heap[s].d && heap[r].v < heap[s].v))) s = r;
        if (s == i) break;
        HN t = heap[s]; heap[s] = heap[i]; heap[i] = t;
        i = s;
    }
    return top;
}

int main(void) {
    size_t cap = 1u << 22, len = 0, got;
    ibuf = (char *)malloc(cap);
    while ((got = fread(ibuf + len, 1, cap - len - 1, stdin)) > 0) {
        len += got;
        if (len + 1 >= cap) { cap <<= 1; ibuf = (char *)realloc(ibuf, cap); }
    }
    ibuf[len] = '\0';
    ilen = len;
    ipos = 0;

    int n = read_int(), m = read_int(), q = read_int();

    int *eu = (int *)malloc(sizeof(int) * (size_t)m);
    int *ev = (int *)malloc(sizeof(int) * (size_t)m);
    ll *ec = (ll *)malloc(sizeof(ll) * (size_t)m);
    ll *ed = (ll *)malloc(sizeof(ll) * (size_t)m);
    int *degF = (int *)calloc((size_t)n + 2, sizeof(int));
    int *degR = (int *)calloc((size_t)n + 2, sizeof(int));

    for (int i = 0; i < m; i++) {
        int u = read_int(), v = read_int();
        ll c = (ll)read_int(), d = (ll)read_int();
        eu[i] = u; ev[i] = v; ec[i] = c; ed[i] = d;
        degF[u]++;
        degR[v]++;
    }

    /* 正向图（现金 c）与反向图（旅游金 d）的 CSR */
    int *headF = (int *)malloc(sizeof(int) * (size_t)(n + 2));
    int *headR = (int *)malloc(sizeof(int) * (size_t)(n + 2));
    headF[1] = headR[1] = 0;
    for (int u = 1; u <= n; u++) {
        headF[u + 1] = headF[u] + degF[u];
        headR[u + 1] = headR[u] + degR[u];
    }
    int *adjF = (int *)malloc(sizeof(int) * (size_t)m);
    int *adjR = (int *)malloc(sizeof(int) * (size_t)m);
    ll *wF = (ll *)malloc(sizeof(ll) * (size_t)m);
    ll *wR = (ll *)malloc(sizeof(ll) * (size_t)m);
    int *curF = (int *)malloc(sizeof(int) * (size_t)(n + 2));
    int *curR = (int *)malloc(sizeof(int) * (size_t)(n + 2));
    for (int i = 0; i <= n + 1; i++) { curF[i] = headF[i]; curR[i] = headR[i]; }
    for (int i = 0; i < m; i++) {
        int p = curF[eu[i]]++;
        adjF[p] = ev[i];
        wF[p] = ec[i];
        int r = curR[ev[i]]++;
        adjR[r] = eu[i];
        wR[r] = ed[i];
    }

    ll *a = (ll *)malloc(sizeof(ll) * (size_t)(n + 1));
    for (int i = 1; i <= n; i++) a[i] = (ll)read_int();

    ll *C = (ll *)malloc(sizeof(ll) * (size_t)(n + 1));
    ll *D = (ll *)malloc(sizeof(ll) * (size_t)(n + 1));
    for (int i = 1; i <= n; i++) { C[i] = INF; D[i] = INF; }

    hcap = 16;
    hn = 0;
    heap = (HN *)malloc(sizeof(HN) * (size_t)hcap);

    /* 两遍 Dijkstra */
    C[1] = 0;
    hpush(0, 1);
    while (hn > 0) {
        HN t = hpop();
        if (t.d != C[t.v]) continue;
        for (int i = headF[t.v], e = headF[t.v + 1]; i < e; i++) {
            int v = adjF[i];
            if (C[v] > t.d + wF[i]) {
                C[v] = t.d + wF[i];
                hpush(C[v], v);
            }
        }
    }

    hn = 0;
    D[n] = 0;
    hpush(0, n);
    while (hn > 0) {
        HN t = hpop();
        if (t.d != D[t.v]) continue;
        for (int i = headR[t.v], e = headR[t.v + 1]; i < e; i++) {
            int v = adjR[i];
            if (D[v] > t.d + wR[i]) {
                D[v] = t.d + wR[i];
                hpush(D[v], v);
            }
        }
    }

    /* 每个城市的代价：C[i] + ceil(D[i] / a[i])；用懒删除小顶堆维护全局最小 */
    ll *val = (ll *)malloc(sizeof(ll) * (size_t)(n + 2));
    hn = 0;
    for (int i = 1; i <= n; i++) {
        if (C[i] < INF && D[i] < INF) {
            val[i] = C[i] + (D[i] + a[i] - 1) / a[i];
            hpush(val[i], i);
        } else {
            val[i] = INF;
        }
    }

    for (int qi = 0; qi < q; qi++) {
        int x = read_int();
        ll na = (ll)read_int();
        a[x] = na;
        if (C[x] < INF && D[x] < INF) {
            val[x] = C[x] + (D[x] + a[x] - 1) / a[x];
            hpush(val[x], x);
        } else {
            val[x] = INF;
        }
        while (hn > 0 && heap[0].d != val[heap[0].v]) hpop();
        printf("%lld\n", heap[0].d);
    }
    return 0;
}
