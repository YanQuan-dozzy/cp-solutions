#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 1016: Kruskal + 同权边组内查环，判 MST 是否唯一 */

#define MAXM 100005

typedef struct { int u, v, w; } Edge;

static Edge es[MAXM];
static int p[505], tp[505];

static int cmpEdge(const void* a, const void* b) {
    const Edge* x = (const Edge*)a;
    const Edge* y = (const Edge*)b;
    return x->w - y->w;
}

static int find(int* arr, int x) {
    while (arr[x] != x) { arr[x] = arr[arr[x]]; x = arr[x]; }
    return x;
}

int main(void) {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i < m; ++i)
        scanf("%d %d %d", &es[i].u, &es[i].v, &es[i].w);
    qsort(es, m, sizeof(Edge), cmpEdge);

    for (int i = 0; i <= n; ++i) p[i] = i;
    long long total = 0;
    int used = 0;
    int unique = 1;

    int i = 0;
    while (i < m) {
        int j = i;
        while (j < m && es[j].w == es[i].w) ++j;

        /* 组内临时并查集，检测同权跨分量边是否成环 */
        for (int k = 0; k <= n; ++k) tp[k] = k;
        for (int k = i; k < j; ++k) {
            int a = find(p, es[k].u), b = find(p, es[k].v);
            if (a == b) continue;
            int ra = find(tp, a), rb = find(tp, b);
            if (ra == rb) unique = 0;
            else tp[ra] = rb;
        }
        for (int k = i; k < j; ++k) {
            int a = find(p, es[k].u), b = find(p, es[k].v);
            if (a != b) {
                p[a] = b;
                total += es[k].w;
                ++used;
            }
        }
        i = j;
    }

    if (used != n - 1) {
        int comps = 0;
        for (int i2 = 1; i2 <= n; ++i2)
            if (find(p, i2) == i2) ++comps;
        printf("No MST\n%d\n", comps);
        return 0;
    }
    printf("%lld\n%s\n", total, unique ? "Yes" : "No");
    return 0;
}
