#include <stdio.h>

#define MAXN 100005

static int par[MAXN];
static int deg[MAXN];
static int cstart[MAXN];   /* 子结点在 child[] 中的起始下标 */
static int child[MAXN];
static int fill[MAXN];
static int stk[MAXN];

int main(void) {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    int root = 1;
    for (int i = 1; i <= n; ++i) {
        scanf("%d", &par[i]);
        if (par[i] == 0) root = i;
        else ++deg[par[i]];
    }

    int k = deg[root];
    int full = 1;
    for (int i = 1; i <= n; ++i)
        if (deg[i] != 0 && deg[i] != k) full = 0;

    /* CSR 建子结点表：i 从小到大插入，天然按编号升序 */
    cstart[1] = 0;
    for (int i = 1; i <= n; ++i) cstart[i + 1] = cstart[i] + deg[i];
    int *cur = fill; /* 填充游标 */
    for (int i = 1; i <= n; ++i) cur[i] = cstart[i];
    for (int i = 1; i <= n; ++i) {
        if (par[i] != 0) {
            child[cur[par[i]]++] = i;
        }
    }

    printf("%d %s\n", k, full ? "yes" : "no");
    printf("%d", root);

    /* 迭代前序：栈中弹出一个就输出，再把孩子按逆序压栈 */
    int top = 0;
    stk[top++] = root;
    while (top > 0) {
        int v = stk[--top];
        if (v != root) printf(" %d", v);
        for (int j = cstart[v + 1] - 1; j >= cstart[v]; --j)
            stk[top++] = child[j];
    }
    return 0;
}
