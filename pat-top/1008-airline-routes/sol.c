/* 1008 Airline Routes
 * A 与 B 可往返 <=> 同属一个强连通分量。迭代 Tarjan（前向星 + 显式栈）。
 * 复杂度 O(N + M + K)。
 */
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    int *head = (int *)malloc(sizeof(int) * (size_t)(n + 1));
    int *nxt = (int *)malloc(sizeof(int) * (size_t)(m > 0 ? m : 1));
    int *to = (int *)malloc(sizeof(int) * (size_t)(m > 0 ? m : 1));
    int *disc = (int *)calloc((size_t)(n + 1), sizeof(int));
    int *low = (int *)calloc((size_t)(n + 1), sizeof(int));
    int *comp = (int *)calloc((size_t)(n + 1), sizeof(int));
    int *cur = (int *)malloc(sizeof(int) * (size_t)(n + 1));
    char *onstk = (char *)calloc((size_t)(n + 1), 1);
    int *stk = (int *)malloc(sizeof(int) * (size_t)(n + 1));
    int *cs = (int *)malloc(sizeof(int) * (size_t)(n + 1));
    if (!head || !nxt || !to || !disc || !low || !comp || !cur || !onstk || !stk || !cs)
        return 0;

    for (int i = 1; i <= n; ++i) head[i] = -1;
    for (int i = 0; i < m; ++i) {
        int u, v;
        if (scanf("%d %d", &u, &v) != 2) break;
        to[i] = v;
        nxt[i] = head[u];
        head[u] = i;
    }

    int timer = 0, ncomp = 0;
    int stk_top = 0, cs_top = 0;

    for (int s = 1; s <= n; ++s) {
        if (disc[s]) continue;
        cs[cs_top++] = s;
        disc[s] = low[s] = ++timer;
        stk[stk_top++] = s;
        onstk[s] = 1;
        cur[s] = head[s];
        while (cs_top > 0) {
            int u = cs[cs_top - 1];
            if (cur[u] != -1) {
                int e = cur[u];
                cur[u] = nxt[e];
                int v = to[e];
                if (!disc[v]) {
                    disc[v] = low[v] = ++timer;
                    stk[stk_top++] = v;
                    onstk[v] = 1;
                    cs[cs_top++] = v;
                    cur[v] = head[v];
                } else if (onstk[v]) {
                    if (disc[v] < low[u]) low[u] = disc[v];
                }
            } else {
                --cs_top;
                if (cs_top > 0) {
                    int p = cs[cs_top - 1];
                    if (low[u] < low[p]) low[p] = low[u];
                }
                if (low[u] == disc[u]) {
                    ++ncomp;
                    while (1) {
                        int w = stk[--stk_top];
                        onstk[w] = 0;
                        comp[w] = ncomp;
                        if (w == u) break;
                    }
                }
            }
        }
    }

    int k;
    if (scanf("%d", &k) != 1) k = 0;
    char *out = (char *)malloc((size_t)k * 4 + 4);
    if (!out) return 0;
    size_t olen = 0;
    for (int i = 0; i < k; ++i) {
        int u, v;
        if (scanf("%d %d", &u, &v) != 2) break;
        if (comp[u] == comp[v]) {
            out[olen++] = 'Y'; out[olen++] = 'e'; out[olen++] = 's'; out[olen++] = '\n';
        } else {
            out[olen++] = 'N'; out[olen++] = 'o'; out[olen++] = '\n';
        }
    }
    fwrite(out, 1, olen, stdout);

    free(head); free(nxt); free(to); free(disc); free(low); free(comp);
    free(cur); free(onstk); free(stk); free(cs); free(out);
    return 0;
}
