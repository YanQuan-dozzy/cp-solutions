#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    int *val = (int *)malloc(sizeof(int) * (size_t)(n + 1));
    int *lc = (int *)calloc((size_t)n + 1, sizeof(int));
    int *rc = (int *)calloc((size_t)n + 1, sizeof(int));

    int root = 0, cnt = 0;
    for (int i = 0; i < n; ++i) {
        int x;
        scanf("%d", &x);
        ++cnt;
        int id = cnt;
        val[id] = x;
        if (root == 0) { root = id; continue; }
        int u = root;
        for (;;) {
            if (x > val[u]) {
                if (lc[u]) u = lc[u];
                else { lc[u] = id; break; }
            } else {
                if (rc[u]) u = rc[u];
                else { rc[u] = id; break; }
            }
        }
    }

    int *qnode = (int *)malloc(sizeof(int) * (size_t)(n + 1));
    int *qidx = (int *)malloc(sizeof(int) * (size_t)(n + 1));
    int head = 0, tail = 0;
    qnode[tail] = root; qidx[tail] = 1; ++tail;
    int maxIndex = 0;
    int first = 1;

    while (head < tail) {
        int u = qnode[head];
        int idx = qidx[head];
        ++head;
        if (!first) printf(" ");
        first = 0;
        printf("%d", val[u]);
        if (idx > maxIndex) maxIndex = idx;
        if (lc[u]) { qnode[tail] = lc[u]; qidx[tail] = idx * 2; ++tail; }
        if (rc[u]) { qnode[tail] = rc[u]; qidx[tail] = idx * 2 + 1; ++tail; }
    }
    printf("\n");
    puts(maxIndex == n ? "YES" : "NO");
    return 0;
}
