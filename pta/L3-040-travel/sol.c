#include <stdio.h>

/* L3-040 人生就像一场旅行 —— Floyd 双关键字（旅费, 心情） */

#define MAXN 505
#define INF 1000000000

static int distCost[MAXN][MAXN];
static unsigned short distMood[MAXN][MAXN];
static int query[MAXN];

int main(void)
{
    int b, n, m, k;
    if (scanf("%d %d %d %d", &b, &n, &m, &k) != 4) return 0;

    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            distCost[i][j] = INF;
            distMood[i][j] = 0;
        }
        distCost[i][i] = 0;
    }

    for (int i = 0; i < m; ++i) {
        int u, v, w, h;
        scanf("%d %d %d %d", &u, &v, &w, &h);
        if (w < distCost[u][v] ||
            (w == distCost[u][v] && h > (int)distMood[u][v])) {
            distCost[u][v] = distCost[v][u] = w;
            distMood[u][v] = distMood[v][u] = (unsigned short)h;
        }
    }

    for (int i = 0; i < k; ++i) scanf("%d", &query[i]);

    for (int mid = 1; mid <= n; ++mid) {
        int *dm = distCost[mid];
        unsigned short *hm = distMood[mid];

        for (int i = 1; i <= n; ++i) {
            if (i == mid) continue;

            int dim = distCost[i][mid];
            if (dim > b) continue;

            int him = distMood[i][mid];
            int *di = distCost[i];
            unsigned short *hi = distMood[i];
            int remain = b - dim;

            for (int j = i + 1; j <= n; ++j) {
                if (j == mid) continue;

                int dmj = dm[j];
                if (dmj > remain) continue;

                int nd = dim + dmj;
                int nh = him + hm[j];

                if (nd < di[j] || (nd == di[j] && nh > (int)hi[j])) {
                    di[j] = nd;
                    hi[j] = (unsigned short)nh;
                    distCost[j][i] = nd;
                    distMood[j][i] = (unsigned short)nh;
                }
            }
        }
    }

    for (int qi = 0; qi < k; ++qi) {
        int s = query[qi];
        static int reachable[MAXN];
        int rc = 0;

        for (int v = 1; v <= n; ++v)
            if (v != s && distCost[s][v] <= b) reachable[rc++] = v;

        if (rc == 0) {
            printf("T_T\n");
            continue;
        }

        for (int i = 0; i < rc; ++i)
            printf("%d%c", reachable[i], i + 1 == rc ? '\n' : ' ');

        int bestMood = 0;
        for (int i = 0; i < rc; ++i)
            if ((int)distMood[s][reachable[i]] > bestMood)
                bestMood = (int)distMood[s][reachable[i]];

        int first = 1;
        for (int i = 0; i < rc; ++i) {
            if ((int)distMood[s][reachable[i]] == bestMood) {
                if (!first) printf(" ");
                printf("%d", reachable[i]);
                first = 0;
            }
        }
        printf("\n");
    }

    return 0;
}
