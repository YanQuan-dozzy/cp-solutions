#include <stdio.h>

#define MAXN 505
#define INF ((long long)4e18)

static long long d[MAXN][MAXN];   /* 500*500*8 ≈ 2MB，放全局 */
static int gender[MAXN];          /* 0 女，1 男 */
static long long mx[MAXN];

int main(void) {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            d[i][j] = (i == j ? 0 : INF);

    for (int i = 1; i <= n; ++i) {
        char g;
        int k;
        scanf(" %c %d", &g, &k);
        gender[i] = (g == 'M');
        for (int j = 0; j < k; ++j) {
            int v, w;
            scanf("%d:%d", &v, &w);
            if (w < d[i][v]) d[i][v] = w;
        }
    }

    for (int k = 1; k <= n; ++k)
        for (int i = 1; i <= n; ++i) {
            if (d[i][k] == INF) continue;
            long long dik = d[i][k];
            for (int j = 1; j <= n; ++j) {
                if (d[k][j] == INF) continue;
                long long v = dik + d[k][j];
                if (v < d[i][j]) d[i][j] = v;
            }
        }

    for (int x = 1; x <= n; ++x) {
        long long m = 0;
        for (int y = 1; y <= n; ++y) {
            if (gender[y] == gender[x]) continue;
            if (d[y][x] == INF) { m = INF; break; }
            if (d[y][x] > m) m = d[y][x];
        }
        mx[x] = m;
    }

    for (int g = 0; g < 2; ++g) {
        long long best = INF;
        for (int x = 1; x <= n; ++x)
            if (gender[x] == g && mx[x] < best) best = mx[x];
        int first = 1;
        for (int x = 1; x <= n; ++x) {
            if (gender[x] != g || mx[x] != best) continue;
            if (!first) putchar(' ');
            printf("%d", x);
            first = 0;
        }
        putchar('\n');
    }
    return 0;
}
