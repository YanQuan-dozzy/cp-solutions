#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n, T;
    if (scanf("%d %d", &n, &T) != 2) return 0;
    if (n <= 0) { return 0; }

    int *c = (int *)malloc(sizeof(int) * (size_t)(n + 1));
    int *S0 = (int *)malloc(sizeof(int) * (size_t)(n + 1));
    int *S1 = (int *)malloc(sizeof(int) * (size_t)(n + 1));
    int *ans = (int *)malloc(sizeof(int) * (size_t)(n + 1));
    int *S[2];
    int top[2] = {0, 0};
    if (!c || !S0 || !S1 || !ans) return 0;
    S[0] = S0;
    S[1] = S1;

    for (int i = 1; i <= n; ++i) scanf("%d", &c[i]);

    int sn = 0;
    for (int i = n; i >= 1; --i) S[sn][top[sn]++] = i;

    int ac = 0;
    while (top[0] > 0 || top[1] > 0) {
        while (top[sn] > 0) {
            int id = S[sn][--top[sn]];
            if (c[id] > T) S[sn ^ 1][top[sn ^ 1]++] = id;   /* 太乱：叠到另一边 */
            else ans[ac++] = id;                            /* 合格：批改 */
        }
        if (top[sn ^ 1] > 0) {
            long long sum = 0;
            int other = sn ^ 1;
            for (int k = 0; k < top[other]; ++k) sum += c[S[other][k]];
            T = (int)(sum / top[other]);
            sn ^= 1;
        }
    }

    for (int i = 0; i < ac; ++i) {
        if (i) putchar(' ');
        printf("%d", ans[i]);
    }
    putchar('\n');

    free(c); free(S0); free(S1); free(ans);
    return 0;
}
