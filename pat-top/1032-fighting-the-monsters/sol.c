#include <stdio.h>
#include <stdlib.h>

/* 1032: 拟阵贪心，(power 升序, weapon 降序) 的 Kruskal */

typedef struct { int u, v, power, weapon, id; } Edge;

static Edge es[100005];
static int parent[10005];

static int cmpEdge(const void* a, const void* b) {
    const Edge* x = (const Edge*)a;
    const Edge* y = (const Edge*)b;
    if (x->power != y->power) return x->power - y->power;
    if (x->weapon != y->weapon) return y->weapon - x->weapon;
    return x->id - y->id;
}

static int cmpInt(const void* a, const void* b) { return *(const int*)a - *(const int*)b; }

static int find(int x) {
    while (parent[x] != x) { parent[x] = parent[parent[x]]; x = parent[x]; }
    return x;
}

int main(void) {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    for (int i = 0; i < M; ++i) {
        scanf("%d %d %d %d", &es[i].u, &es[i].v, &es[i].power, &es[i].weapon);
        es[i].id = i + 1;
    }
    qsort(es, M, sizeof(Edge), cmpEdge);

    for (int i = 0; i < N; ++i) parent[i] = i;
    long long sp = 0, sw = 0;
    static int picked[100005];
    int pn = 0;
    for (int i = 0; i < M; ++i) {
        int a = find(es[i].u), b = find(es[i].v);
        if (a != b) {
            parent[a] = b;
            sp += es[i].power;
            sw += es[i].weapon;
            picked[pn++] = es[i].id;
        }
    }
    qsort(picked, pn, sizeof(int), cmpInt);
    printf("%lld %lld\n", sp, sw);
    for (int i = 0; i < pn; ++i) printf(i ? " %d" : "%d", picked[i]);
    printf("\n");
    return 0;
}
