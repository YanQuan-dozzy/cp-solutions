#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    int n, m, k;
    if (scanf("%d %d %d", &n, &m, &k) != 3) return 0;

    int *eu = (int *)malloc(sizeof(int) * (size_t)(m > 0 ? m : 1));
    int *ev = (int *)malloc(sizeof(int) * (size_t)(m > 0 ? m : 1));
    int *deg = (int *)calloc((size_t)n + 1, sizeof(int));

    for (int i = 0; i < m; ++i) {
        scanf("%d %d", &eu[i], &ev[i]);
        ++deg[eu[i]]; ++deg[ev[i]];
    }

    /* CSR */
    int *start = (int *)malloc(sizeof(int) * (size_t)(n + 2));
    start[1] = 0;
    for (int i = 1; i <= n; ++i) start[i + 1] = start[i] + deg[i];
    int *fill = (int *)malloc(sizeof(int) * (size_t)(n + 2));
    for (int i = 1; i <= n + 1; ++i) fill[i] = start[i];
    int *adj = (int *)malloc(sizeof(int) * (size_t)(2 * m > 0 ? 2 * m : 1));
    for (int i = 0; i < m; ++i) {
        adj[fill[eu[i]]++] = ev[i];
        adj[fill[ev[i]]++] = eu[i];
    }

    int *dist = (int *)malloc(sizeof(int) * (size_t)(n + 1));
    int *q = (int *)malloc(sizeof(int) * (size_t)(n + 1));

    for (int qi = 0; qi < k; ++qi) {
        int s;
        scanf("%d", &s);
        for (int i = 1; i <= n; ++i) dist[i] = -1;
        int head = 0, tail = 0;
        dist[s] = 0;
        q[tail++] = s;
        int mx = 0, ans = 0;
        while (head < tail) {
            int u = q[head++];
            for (int e = start[u]; e < start[u + 1]; ++e) {
                int v = adj[e];
                if (dist[v] != -1) continue;
                dist[v] = dist[u] + 1;
                q[tail++] = v;
                if (dist[v] > mx) { mx = dist[v]; ans = v; }
                else if (dist[v] == mx && v < ans) ans = v;
            }
        }
        printf("%d\n", mx == 0 ? 0 : ans);
    }
    return 0;
}
