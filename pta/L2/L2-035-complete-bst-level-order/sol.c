#include <stdio.h>
#include <stdlib.h>

#define MAXN 100005

static int n;
static int a[MAXN], b[MAXN];
static int top = 1;

static void dfs(int x) {
    if (x <= n) {
        dfs(x * 2);
        dfs(x * 2 + 1);
        b[x] = a[top++];
    }
}

int main(void) {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; ++i) scanf("%d", &a[i]);
    dfs(1);
    for (int i = 1; i <= n; ++i) {
        if (i != 1) putchar(' ');
        printf("%d", b[i]);
    }
    return 0;
}
