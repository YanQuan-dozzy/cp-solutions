#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXS 10000
#define MAXV 10005

static int staIdOfCode[MAXS];
static int staCode[MAXS];
static int nsta = 0;

static int nodeCompany[MAXV], nodeStation[MAXV];
static int lineStart[105], lineLen[105];

static int gcnt[MAXS], gstart[MAXS + 1], gitem[MAXV], gfill[MAXS];

typedef struct { int to, ne, nt, nxt; } Edge;
static Edge *edges;
static int ecnt = 0;
static int head[MAXV];

static void addEdge(int u, int v, int ne, int nt) {
    edges[ecnt].to = v; edges[ecnt].ne = ne; edges[ecnt].nt = nt;
    edges[ecnt].nxt = head[u]; head[u] = ecnt++;
    edges[ecnt].to = u; edges[ecnt].ne = ne; edges[ecnt].nt = nt;
    edges[ecnt].nxt = head[v]; head[v] = ecnt++;
}

typedef struct { int de, dt, u; } HE;
static HE *heap;
static int hn = 0;

static int hless(const HE *a, const HE *b) {
    if (a->de != b->de) return a->de < b->de;
    if (a->dt != b->dt) return a->dt < b->dt;
    return a->u < b->u;
}

static void hpush(int de, int dt, int u) {
    int i = hn++;
    heap[i].de = de; heap[i].dt = dt; heap[i].u = u;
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

typedef struct { int company, from, to; } Leg;

int main(void) {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    for (int i = 0; i < MAXS; ++i) staIdOfCode[i] = -1;

    int V = 0;
    for (int i = 0; i < N; ++i) {
        int M;
        scanf("%d", &M);
        lineStart[i] = V;
        lineLen[i] = M;
        for (int j = 0; j < M; ++j) {
            char buf[16];
            scanf("%15s", buf);
            int code = atoi(buf);
            int sid = staIdOfCode[code];
            if (sid < 0) {
                sid = nsta++;
                staIdOfCode[code] = sid;
                staCode[sid] = code;
            }
            nodeCompany[V] = i;
            nodeStation[V] = sid;
            ++V;
        }
    }

    for (int s = 0; s < nsta; ++s) gcnt[s] = 0;
    for (int u = 0; u < V; ++u) ++gcnt[nodeStation[u]];
    gstart[0] = 0;
    for (int s = 0; s < nsta; ++s) {
        gstart[s + 1] = gstart[s] + gcnt[s];
        gfill[s] = gstart[s];
    }
    for (int u = 0; u < V; ++u) {
        int s = nodeStation[u];
        gitem[gfill[s]++] = u;
    }

    long long cap = 2;
    for (int i = 0; i < N; ++i)
        if (lineLen[i] > 1) cap += 2LL * (lineLen[i] - 1);
    for (int s = 0; s < nsta; ++s)
        cap += 1LL * gcnt[s] * (gcnt[s] - 1);
    edges = (Edge *)malloc(sizeof(Edge) * (size_t)cap);
    heap = (HE *)malloc(sizeof(HE) * (size_t)(cap + 4 * V + 16));
    for (int u = 0; u < V; ++u) head[u] = -1;

    for (int i = 0; i < N; ++i)
        for (int j = 0; j + 1 < lineLen[i]; ++j)
            addEdge(lineStart[i] + j, lineStart[i] + j + 1, 1, 0);

    for (int s = 0; s < nsta; ++s)
        for (int a = gstart[s]; a < gstart[s + 1]; ++a)
            for (int b = a + 1; b < gstart[s + 1]; ++b) {
                int u = gitem[a], v = gitem[b];
                int t = (nodeCompany[u] == nodeCompany[v]) ? 0 : 1;
                addEdge(u, v, 0, t);
            }

    int K;
    if (scanf("%d", &K) != 1) return 0;

    const int INF = 1000000000;
    int *distE = (int *)malloc(sizeof(int) * (size_t)V);
    int *distT = (int *)malloc(sizeof(int) * (size_t)V);
    int *parent = (int *)malloc(sizeof(int) * (size_t)V);
    int *path = (int *)malloc(sizeof(int) * (size_t)(V + 1));
    Leg *legs = (Leg *)malloc(sizeof(Leg) * (size_t)V);
    Leg *merged = (Leg *)malloc(sizeof(Leg) * (size_t)V);

    while (K--) {
        char sa[16], sb[16];
        scanf("%15s %15s", sa, sb);
        int ca = atoi(sa), cb = atoi(sb);
        int sStart = (ca >= 0 && ca < MAXS) ? staIdOfCode[ca] : -1;
        int sEnd = (cb >= 0 && cb < MAXS) ? staIdOfCode[cb] : -1;

        if (sStart < 0 || sEnd < 0) {
            printf("Sorry, no line is available.\n");
            continue;
        }
        if (sStart == sEnd) {
            printf("0\n");
            continue;
        }

        for (int u = 0; u < V; ++u) { distE[u] = INF; distT[u] = INF; parent[u] = -1; }
        hn = 0;
        for (int a = gstart[sStart]; a < gstart[sStart + 1]; ++a) {
            int u = gitem[a];
            distE[u] = 0; distT[u] = 0;
            hpush(0, 0, u);
        }

        while (hn > 0) {
            HE cur = hpop();
            if (cur.de != distE[cur.u] || cur.dt != distT[cur.u]) continue;
            for (int e = head[cur.u]; e != -1; e = edges[e].nxt) {
                int v = edges[e].to;
                int ne = cur.de + edges[e].ne;
                int nt = cur.dt + edges[e].nt;
                if (ne < distE[v] || (ne == distE[v] && nt < distT[v])) {
                    distE[v] = ne; distT[v] = nt;
                    parent[v] = cur.u;
                    hpush(ne, nt, v);
                }
            }
        }

        int best = -1;
        for (int a = gstart[sEnd]; a < gstart[sEnd + 1]; ++a) {
            int u = gitem[a];
            if (best == -1 ||
                distE[u] < distE[best] ||
                (distE[u] == distE[best] && distT[u] < distT[best]))
                best = u;
        }
        if (best == -1 || distE[best] == INF) {
            printf("Sorry, no line is available.\n");
            continue;
        }

        int P = 0;
        for (int u = best; u != -1; u = parent[u]) path[P++] = u;
        for (int i = 0, j = P - 1; i < j; ++i, --j) {
            int t = path[i]; path[i] = path[j]; path[j] = t;
        }

        int nl = 0;
        int i = 0;
        while (i + 1 < P) {
            int u = path[i], v = path[i + 1];
            if (nodeStation[u] == nodeStation[v]) { ++i; continue; }
            int company = nodeCompany[u];
            int from = nodeStation[u];
            int j = i;
            while (j + 1 < P &&
                   nodeStation[path[j]] != nodeStation[path[j + 1]] &&
                   nodeCompany[path[j]] == company)
                ++j;
            int to = nodeStation[path[j]];
            legs[nl].company = company; legs[nl].from = from; legs[nl].to = to;
            ++nl;
            i = j;
        }

        int nm = 0;
        for (int q = 0; q < nl; ++q) {
            if (nm > 0 && merged[nm - 1].company == legs[q].company &&
                merged[nm - 1].to == legs[q].from) {
                merged[nm - 1].to = legs[q].to;
            } else {
                merged[nm++] = legs[q];
            }
        }

        printf("%d\n", distE[best]);
        for (int q = 0; q < nm; ++q)
            printf("Go by the line of company #%d from %04d to %04d.\n",
                   merged[q].company + 1, staCode[merged[q].from], staCode[merged[q].to]);
    }
    return 0;
}
