/* L2-013 红色警报：每次摧毁后 BFS 统计连通块个数 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    int *head = (int *)malloc(sizeof(int) * (size_t)n);
    for (int i = 0; i < n; ++i) head[i] = -1;
    int *to = (int *)malloc(sizeof(int) * (size_t)(2 * m + 1));
    int *nxt = (int *)malloc(sizeof(int) * (size_t)(2 * m + 1));
    int ec = 0;
    for (int i = 0; i < m; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        to[ec] = b; nxt[ec] = head[a]; head[a] = ec++;
        to[ec] = a; nxt[ec] = head[b]; head[b] = ec++;
    }

    int k;
    scanf("%d", &k);
    int *q = (int *)malloc(sizeof(int) * (size_t)k);
    for (int i = 0; i < k; ++i) scanf("%d", &q[i]);

    char *dead = (char *)calloc((size_t)n, 1);
    char *vis = (char *)malloc((size_t)n);
    int *queue = (int *)malloc(sizeof(int) * (size_t)n);

    int prev, alive = n;
    /* 第一次统计 */
    memset(vis, 0, (size_t)n);
    prev = 0;
    for (int s = 0; s < n; ++s) {
        if (dead[s] || vis[s]) continue;
        ++prev;
        int qh = 0, qt = 0;
        queue[qt++] = s;
        vis[s] = 1;
        while (qh < qt) {
            int u = queue[qh++];
            for (int e = head[u]; e != -1; e = nxt[e]) {
                int v = to[e];
                if (!dead[v] && !vis[v]) {
                    vis[v] = 1;
                    queue[qt++] = v;
                }
            }
        }
    }

    for (int i = 0; i < k; ++i) {
        int c = q[i];
        dead[c] = 1;
        --alive;

        memset(vis, 0, (size_t)n);
        int now = 0;
        for (int s = 0; s < n; ++s) {
            if (dead[s] || vis[s]) continue;
            ++now;
            int qh = 0, qt = 0;
            queue[qt++] = s;
            vis[s] = 1;
            while (qh < qt) {
                int u = queue[qh++];
                for (int e = head[u]; e != -1; e = nxt[e]) {
                    int v = to[e];
                    if (!dead[v] && !vis[v]) {
                        vis[v] = 1;
                        queue[qt++] = v;
                    }
                }
            }
        }

        if (now > prev) printf("Red Alert: City %d is lost!\n", c);
        else printf("City %d is lost.\n", c);
        prev = now;
        if (alive == 0) printf("Game Over.\n");
    }
    return 0;
}
