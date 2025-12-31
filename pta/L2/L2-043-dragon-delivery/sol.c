#include <stdio.h>

#define MAXN 100005

static int par[MAXN];
static int depth[MAXN];
static char covered[MAXN];
static int path[MAXN];

int main(void) {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    int root = 1;
    for (int i = 1; i <= n; ++i) {
        scanf("%d", &par[i]);
        if (par[i] == -1) root = i;
    }

    for (int i = 1; i <= n; ++i) depth[i] = -1;
    depth[root] = 0;
    for (int i = 1; i <= n; ++i) {
        if (depth[i] >= 0) continue;
        int plen = 0;
        int u = i;
        while (u != -1 && depth[u] < 0) {
            path[plen++] = u;
            u = par[u];
        }
        int d = (u == -1 ? -1 : depth[u]);
        for (int k = plen - 1; k >= 0; --k) depth[path[k]] = ++d;
    }

    covered[root] = 1;
    long long edges = 0;
    int mx = 0;
    for (int q = 0; q < m; ++q) {
        int x;
        scanf("%d", &x);
        if (depth[x] > mx) mx = depth[x];
        while (x != -1 && !covered[x]) {
            covered[x] = 1;
            ++edges;
            x = par[x];
        }
        printf("%lld\n", 2 * edges - mx);
    }
    return 0;
}
