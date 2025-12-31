#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

int main(void) {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    if (n <= 0) return 0;

    int *wt = (int *)malloc(sizeof(int) * (size_t)n);
    int *head = (int *)malloc(sizeof(int) * (size_t)n);
    int *nxt = (int *)malloc(sizeof(int) * (size_t)n);
    int *to = (int *)malloc(sizeof(int) * (size_t)n);
    int *bottle = (int *)malloc(sizeof(int) * (size_t)n);
    int *stk = (int *)malloc(sizeof(int) * (size_t)n);
    int *ans = (int *)malloc(sizeof(int) * (size_t)n);
    if (!wt || !head || !nxt || !to || !bottle || !stk || !ans) return 0;

    for (int i = 0; i < n; ++i) { head[i] = -1; wt[i] = 0; bottle[i] = 0; }

    for (int i = 1; i < n; ++i) {
        int j, s;
        scanf("%d %d", &j, &s);
        wt[i] = s;
        to[i] = i;
        nxt[i] = head[j];      /* j == 0 表示根 */
        head[j] = i;
    }

    /* 自顶向下：瓶颈 = min(父瓶颈, 边权) */
    int top = 0;
    bottle[0] = INT_MAX;
    stk[top++] = 0;
    while (top > 0) {
        int u = stk[--top];
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            int b = bottle[u] < wt[v] ? bottle[u] : wt[v];
            bottle[v] = b;
            stk[top++] = v;
        }
    }

    int best = -1, an = 0;
    for (int i = 1; i < n; ++i) {
        if (head[i] == -1) {          /* 叶子 */
            if (bottle[i] > best) { best = bottle[i]; an = 0; ans[an++] = i; }
            else if (bottle[i] == best) ans[an++] = i;
        }
    }

    printf("%d\n", best);
    for (int i = 0; i < an; ++i) {
        if (i) putchar(' ');
        printf("%d", ans[i]);
    }
    putchar('\n');

    free(wt); free(head); free(nxt); free(to);
    free(bottle); free(stk); free(ans);
    return 0;
}
