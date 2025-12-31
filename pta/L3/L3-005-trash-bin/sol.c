#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef long long ll;

#define MAXV 1105
#define MAXE 20005

static int head[MAXV], nxt[MAXE], to[MAXE], wgt[MAXE];
static int ecnt = 0;

static void addEdge(int u, int v, int w) {
    to[ecnt] = v; wgt[ecnt] = w; nxt[ecnt] = head[u]; head[u] = ecnt++;
}

/* 二叉小顶堆 */
typedef struct { ll d; int u; } HE;
static HE heap[MAXE];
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

static int parse(const char *s, int N) {
    if (s[0] == 'G') return N + atoi(s + 1);
    return atoi(s);
}

int main(void) {
    int N, M, K, DS;
    if (scanf("%d %d %d %d", &N, &M, &K, &DS) != 4) return 0;
    int V = N + M;
    memset(head, -1, sizeof(head));

    char s1[16], s2[16];
    for (int i = 0; i < K; ++i) {
        int d;
        scanf("%s %s %d", s1, s2, &d);
        int u = parse(s1, N), v = parse(s2, N);
        addEdge(u, v, d);
        addEdge(v, u, d);
    }

    const ll INF = (ll)4e18;
    ll *dist = (ll *)malloc(sizeof(ll) * (size_t)(V + 1));
    int bestIdx = -1;
    ll bestMin = -1, bestSum = 0;

    for (int g = 1; g <= M; ++g) {
        int src = N + g;
        for (int i = 0; i <= V; ++i) dist[i] = INF;
        hn = 0;
        dist[src] = 0;
        hpush(0, src);
        while (hn > 0) {
            HE cur = hpop();
            if (cur.d != dist[cur.u]) continue;
            for (int e = head[cur.u]; e != -1; e = nxt[e]) {
                ll nd = cur.d + wgt[e];
                if (nd < dist[to[e]]) {
                    dist[to[e]] = nd;
                    hpush(nd, to[e]);
                }
            }
        }
        ll mn = INF, sum = 0;
        int ok = 1;
        for (int i = 1; i <= N; ++i) {
            if (dist[i] == INF || dist[i] > DS) { ok = 0; break; }
            if (dist[i] < mn) mn = dist[i];
            sum += dist[i];
        }
        if (!ok) continue;
        if (mn > bestMin || (mn == bestMin && sum < bestSum)) {
            bestMin = mn; bestSum = sum; bestIdx = g;
        }
    }

    if (bestIdx == -1) {
        puts("No Solution");
    } else {
        ll kMin = bestMin * 10;
        ll kAvg = (20 * bestSum + N) / (2LL * N);   /* 半值向上 */
        printf("G%d\n%lld.%lld %lld.%lld\n", bestIdx, kMin / 10, kMin % 10, kAvg / 10, kAvg % 10);
    }
    free(dist);
    return 0;
}
