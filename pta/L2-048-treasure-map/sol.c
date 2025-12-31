#include <stdio.h>

#define MAXCELL 100005

static char g[MAXCELL];
static int q[MAXCELL];

int main(void) {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    for (int i = 0; i < n; ++i) scanf("%s", g + (size_t)i * m);

    int islands = 0, treasure = 0;
    for (int si = 0; si < n; ++si) {
        for (int sj = 0; sj < m; ++sj) {
            if (g[(size_t)si * m + sj] == '0') continue;
            ++islands;
            int has = 0;
            int head = 0, tail = 0;
            if (g[(size_t)si * m + sj] >= '2') has = 1;
            g[(size_t)si * m + sj] = '0';
            q[tail++] = si * m + sj;
            while (head < tail) {
                int cur = q[head++];
                int i = cur / m, j = cur % m;
                int ni, nj;
                /* 上 */
                ni = i - 1; nj = j;
                if (ni >= 0 && g[(size_t)ni * m + nj] != '0') {
                    if (g[(size_t)ni * m + nj] >= '2') has = 1;
                    g[(size_t)ni * m + nj] = '0';
                    q[tail++] = ni * m + nj;
                }
                /* 下 */
                ni = i + 1; nj = j;
                if (ni < n && g[(size_t)ni * m + nj] != '0') {
                    if (g[(size_t)ni * m + nj] >= '2') has = 1;
                    g[(size_t)ni * m + nj] = '0';
                    q[tail++] = ni * m + nj;
                }
                /* 左 */
                ni = i; nj = j - 1;
                if (nj >= 0 && g[(size_t)ni * m + nj] != '0') {
                    if (g[(size_t)ni * m + nj] >= '2') has = 1;
                    g[(size_t)ni * m + nj] = '0';
                    q[tail++] = ni * m + nj;
                }
                /* 右 */
                ni = i; nj = j + 1;
                if (nj < m && g[(size_t)ni * m + nj] != '0') {
                    if (g[(size_t)ni * m + nj] >= '2') has = 1;
                    g[(size_t)ni * m + nj] = '0';
                    q[tail++] = ni * m + nj;
                }
            }
            if (has) ++treasure;
        }
    }
    printf("%d %d\n", islands, treasure);
    return 0;
}
