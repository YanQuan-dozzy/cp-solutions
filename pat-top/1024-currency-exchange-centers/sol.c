#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 1024: Kruskal + 同费用分组优先复用已收集的中心 */

typedef struct {
    int u, v, fee;
    char center[8];
} Edge;

static Edge es[10005];
static int parent[10005];
static int picked[10005];

static int cmpEdge(const void* a, const void* b) {
    const Edge* x = (const Edge*)a;
    const Edge* y = (const Edge*)b;
    if (x->fee != y->fee) return x->fee - y->fee;
    return strcmp(x->center, y->center);
}

static int cmpPicked(const void* a, const void* b) {
    return *(const int*)a - *(const int*)b;
}

static int find(int x) {
    while (parent[x] != x) { parent[x] = parent[parent[x]]; x = parent[x]; }
    return x;
}

int main(void) {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    for (int i = 0; i < M; ++i)
        scanf("%d %d %s %d", &es[i].u, &es[i].v, es[i].center, &es[i].fee);
    qsort(es, M, sizeof(Edge), cmpEdge);

    for (int i = 0; i < N; ++i) parent[i] = i;

    /* 已用中心列表 */
    static char used[1005][8];
    int usedN = 0;
    int pickedN = 0;
    long long total = 0;

    int i = 0;
    while (i < M) {
        int j = i;
        while (j < M && es[j].fee == es[i].fee) ++j;

        for (int pass = 0; pass < 2; ++pass) {
            for (int k = i; k < j; ++k) {
                int has = 0;
                for (int u2 = 0; u2 < usedN; ++u2)
                    if (strcmp(used[u2], es[k].center) == 0) { has = 1; break; }
                if ((pass == 0) != has) continue;    /* 第一轮只处理已有的 */
                int a = find(es[k].u), b = find(es[k].v);
                if (a != b) {
                    parent[a] = b;
                    picked[pickedN++] = k;
                    total += es[k].fee;
                    if (pass == 1) strcpy(used[usedN++], es[k].center);
                }
            }
        }
        i = j;
    }

    /* 输出：按中心名字典序、同中心按费用升序 */
    for (int x = 1; x < pickedN; ++x) {
        int v = picked[x];
        int y = x - 1;
        while (y >= 0) {
            int p = picked[y];
            int cf = strcmp(es[p].center, es[v].center);
            if (cf < 0 || (cf == 0 && es[p].fee <= es[v].fee)) break;
            picked[y + 1] = picked[y];
            --y;
        }
        picked[y + 1] = v;
    }

    printf("%d %lld\n", usedN, total);
    for (int k = 0; k < pickedN; ++k)
        printf("%d %d %s %d\n", es[picked[k]].u, es[picked[k]].v,
               es[picked[k]].center, es[picked[k]].fee);
    return 0;
}
