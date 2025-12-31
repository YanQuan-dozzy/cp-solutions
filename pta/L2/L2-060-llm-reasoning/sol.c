#include <stdio.h>
#include <stdlib.h>

typedef struct { int p, v; } Edge;

static int cmp_edge(const void *pa, const void *pb) {
    const Edge *a = (const Edge *)pa;
    const Edge *b = (const Edge *)pb;
    if (a->p != b->p) return (a->p < b->p) - (a->p > b->p);   /* 概率降序 */
    return (a->v > b->v) - (a->v < b->v);                     /* 并列按编号升序 */
}

int main(void) {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    int *U = (int *)malloc(sizeof(int) * (size_t)(m + 1));
    int *P = (int *)malloc(sizeof(int) * (size_t)(m + 1));
    int *V = (int *)malloc(sizeof(int) * (size_t)(m + 1));
    int *deg = (int *)calloc((size_t)(n + 2), sizeof(int));
    int *off = (int *)malloc(sizeof(int) * (size_t)(n + 2));
    Edge *ed = (Edge *)malloc(sizeof(Edge) * (size_t)(m + 1));
    if (!U || !P || !V || !deg || !off || !ed) return 0;

    for (int i = 0; i < m; ++i) {
        scanf("%d %d %d", &U[i], &V[i], &P[i]);
        ++deg[U[i]];
    }

    off[1] = 0;
    for (int u = 1; u <= n; ++u) off[u + 1] = off[u] + deg[u];

    int *cur = (int *)malloc(sizeof(int) * (size_t)(n + 2));
    if (!cur) return 0;
    for (int u = 1; u <= n; ++u) cur[u] = off[u];
    for (int i = 0; i < m; ++i) {
        int pos = cur[U[i]]++;
        ed[pos].p = P[i];
        ed[pos].v = V[i];
    }

    for (int u = 1; u <= n; ++u)
        if (deg[u] > 1) qsort(ed + off[u], (size_t)deg[u], sizeof(Edge), cmp_edge);

    int K;
    scanf("%d", &K);

    int *vis = (int *)calloc((size_t)(n + 1), sizeof(int));
    int *path = (int *)malloc(sizeof(int) * (size_t)(n + 1));
    if (!vis || !path) return 0;

    int stamp = 0;
    for (int q = 0; q < K; ++q) {
        int root;
        scanf("%d", &root);

        ++stamp;
        int plen = 0;
        int v = root;
        vis[v] = stamp;
        path[plen++] = v;

        for (;;) {
            int nxt = -1;
            for (int e = off[v]; e < off[v + 1]; ++e) {
                if (vis[ed[e].v] != stamp) { nxt = ed[e].v; break; }
            }
            if (nxt == -1) break;
            vis[nxt] = stamp;
            path[plen++] = nxt;
            v = nxt;
        }

        for (int i = 0; i < plen; ++i) {
            if (i) printf("->");
            printf("%d", path[i]);
        }
        putchar('\n');
    }

    free(U); free(P); free(V); free(deg); free(off); free(ed);
    free(cur); free(vis); free(path);
    return 0;
}
