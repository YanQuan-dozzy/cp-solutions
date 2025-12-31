#include <stdio.h>
#include <stdlib.h>

typedef unsigned char u8;

int main(void) {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    if (n <= 0) return 0;

    char *tab = (char *)malloc((size_t)n * (size_t)(n + 1));
    for (int i = 0; i < n; ++i) scanf("%s", tab + (size_t)i * (n + 1));

    u8 *edge = (u8 *)calloc((size_t)n * (size_t)n + 1, 1);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            if (i != j && (tab[(size_t)i * (n + 1) + j] == 'W' ||
                           tab[(size_t)j * (n + 1) + i] == 'L'))
                edge[i * n + j] = 1;

    int FULL = (1 << n) - 1;
    size_t masks = (size_t)1u << (unsigned)n;
    size_t gsize = masks * (size_t)(unsigned)n;
    u8 *g = (u8 *)calloc(gsize, 1);

    for (int mask = FULL; mask >= 1; --mask) {
        for (int last = 0; last < n; ++last) {
            if (!((mask >> last) & 1)) continue;
            int ok = 0;
            if (mask == FULL) {
                ok = (last != 0 && edge[last * n + 0]);
            } else {
                int rem = FULL ^ mask;
                while (rem) {
                    int b = __builtin_ctz((unsigned)rem);
                    rem &= rem - 1;
                    if (edge[last * n + b] && g[((size_t)(mask | (1 << b))) * n + b]) {
                        ok = 1;
                        break;
                    }
                }
            }
            g[(size_t)mask * n + last] = (u8)ok;
        }
    }

    int start = 0;
    if (!g[(size_t)(1 << start) * n + start]) {
        puts("No Solution");
        return 0;
    }

    int *ans = (int *)malloc(sizeof(int) * (size_t)n);
    int cnt = 0;
    ans[cnt++] = start + 1;
    int mask = 1 << start, last = start;
    for (int step = 1; step < n; ++step) {
        int pick = -1;
        for (int v = 0; v < n; ++v) {
            if ((mask >> v) & 1) continue;
            if (edge[last * n + v] && g[(size_t)(mask | (1 << v)) * n + v]) {
                pick = v;
                break;
            }
        }
        if (pick < 0) { puts("No Solution"); return 0; }
        ans[cnt++] = pick + 1;
        mask |= 1 << pick;
        last = pick;
    }

    for (int i = 0; i < cnt; ++i) {
        if (i) printf(" ");
        printf("%d", ans[i]);
    }
    printf("\n");
    return 0;
}
