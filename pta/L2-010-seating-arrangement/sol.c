/* L2-010 排座位：朋友关系并查集 + 敌对关系矩阵 */
#include <stdio.h>
#include <stdlib.h>

static int *par;

static int find(int x) {
    while (par[x] != x) {
        par[x] = par[par[x]];
        x = par[x];
    }
    return x;
}

static void unite(int a, int b) {
    a = find(a);
    b = find(b);
    if (a != b) par[a] = b;
}

int main(void) {
    int N, M, K;
    if (scanf("%d %d %d", &N, &M, &K) != 3) return 0;

    par = (int *)malloc(sizeof(int) * (size_t)(N + 1));
    for (int i = 0; i <= N; ++i) par[i] = i;

    size_t side = (size_t)(N + 1);
    char *enemy = (char *)calloc(side * side, 1);

    for (int i = 0; i < M; ++i) {
        int a, b, rel;
        scanf("%d %d %d", &a, &b, &rel);
        if (rel == 1) unite(a, b);
        else enemy[(size_t)a * side + b] = enemy[(size_t)b * side + a] = 1;
    }

    while (K--) {
        int a, b;
        scanf("%d %d", &a, &b);
        int same = (find(a) == find(b));
        int isEnemy = enemy[(size_t)a * side + b];
        if (isEnemy) {
            puts(same ? "OK but..." : "No way");
        } else {
            puts(same ? "No problem" : "OK");
        }
    }
    free(enemy);
    free(par);
    return 0;
}
