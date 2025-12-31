#include <stdio.h>
#include <stdlib.h>

static int n;
static long long A, B;
static long long *ans = NULL;
static int an = 0, cap = 0;

static void push(long long x) {
    if (an == cap) {
        cap = cap ? cap * 2 : 1024;
        long long *p = (long long *)realloc(ans, sizeof(long long) * (size_t)cap);
        if (!p) exit(1);
        ans = p;
    }
    ans[an++] = x;
}

static void dfs(long long pref, int len) {
    if (len == n) {
        if (pref >= A && pref <= B) push(pref);
        return;
    }
    int nl = len + 1;
    int start = (len == 0) ? 1 : 0;   /* 首位不能为 0 */
    for (int d = start; d <= 9; ++d) {
        long long np = pref * 10 + d;
        if (np % nl == 0) dfs(np, nl);
    }
}

int main(void) {
    if (scanf("%d %lld %lld", &n, &A, &B) != 3) return 0;
    dfs(0, 0);

    if (an == 0) {
        printf("No Solution\n");
        free(ans);
        return 0;
    }
    for (int i = 0; i < an; ++i) printf("%lld\n", ans[i]);
    free(ans);
    return 0;
}
