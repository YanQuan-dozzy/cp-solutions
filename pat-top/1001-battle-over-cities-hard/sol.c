/* 1001 Battle Over Cities - Hard Version
 * 枚举被攻占的城市，跳过与它相连的边，对剩余 N-1 个点做 Kruskal。
 * 已存在的公路代价记 0，被毁的用原代价；需要 N-2 条边。
 * 边表只排序一次，之后每个城市线性扫描一遍。
 * 复杂度 O(M log M + N M α(N))。
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int u, v;
    long long cost;
} Edge;

static int parent_[505];

static int find_root(int x) {
    while (parent_[x] != x) {
        parent_[x] = parent_[parent_[x]];
        x = parent_[x];
    }
    return x;
}

static int cmp_edge(const void *pa, const void *pb) {
    long long a = ((const Edge *)pa)->cost;
    long long b = ((const Edge *)pb)->cost;
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

int main(void) {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    Edge *edges = (Edge *)malloc(sizeof(Edge) * (size_t)(m > 0 ? m : 1));
    if (!edges) return 0;
    for (int i = 0; i < m; ++i) {
        int u, v, status;
        long long cost;
        if (scanf("%d %d %lld %d", &u, &v, &cost, &status) != 4) {
            m = i;
            break;
        }
        if (status == 1) cost = 0;
        edges[i].u = u;
        edges[i].v = v;
        edges[i].cost = cost;
    }

    qsort(edges, (size_t)m, sizeof(Edge), cmp_edge);

    const long long INF = 4000000000000000000LL;
    long long max_cost = -1;
    int *answer = (int *)malloc(sizeof(int) * (size_t)(n > 0 ? n : 1));
    if (!answer) { free(edges); return 0; }
    int answer_cnt = 0;

    for (int ban = 1; ban <= n; ++ban) {
        for (int x = 0; x <= n; ++x) parent_[x] = x;
        int need = n - 2;
        int used = 0;
        long long sum = 0;

        if (need > 0) {
            for (int i = 0; i < m; ++i) {
                if (edges[i].u == ban || edges[i].v == ban) continue;
                int a = find_root(edges[i].u);
                int b = find_root(edges[i].v);
                if (a != b) {
                    parent_[a] = b;
                    sum += edges[i].cost;
                    if (++used == need) break;
                }
            }
        }

        long long cost = (need <= 0 || used == need) ? sum : INF;
        if (cost > max_cost) {
            max_cost = cost;
            answer_cnt = 0;
            answer[answer_cnt++] = ban;
        } else if (cost == max_cost) {
            answer[answer_cnt++] = ban;
        }
    }

    if (max_cost == 0) {
        printf("0\n");
        free(edges);
        free(answer);
        return 0;
    }

    for (int i = 0; i < answer_cnt; ++i) {
        if (i) printf(" ");
        printf("%d", answer[i]);
    }
    printf("\n");

    free(edges);
    free(answer);
    return 0;
}
