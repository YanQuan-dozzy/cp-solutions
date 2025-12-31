/* L2-004 这是二叉搜索树吗：递归按先序划分左右子树，输出后序 */
#include <stdio.h>

static int pre[1005];
static int post[1005];
static int pc;

static int build(int l, int r, int mir) {
    if (l > r) return 1;
    int root = pre[l];
    int i = l + 1;
    if (!mir) {
        while (i <= r && pre[i] < root) ++i;
        int j = i;
        while (j <= r && pre[j] >= root) ++j;
        if (j <= r) return 0;
        if (!build(l + 1, i - 1, mir)) return 0;
        if (!build(i, r, mir)) return 0;
    } else {
        while (i <= r && pre[i] >= root) ++i;
        int j = i;
        while (j <= r && pre[j] < root) ++j;
        if (j <= r) return 0;
        if (!build(l + 1, i - 1, mir)) return 0;
        if (!build(i, r, mir)) return 0;
    }
    post[pc++] = root;
    return 1;
}

int main(void) {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    for (int i = 0; i < N; ++i) scanf("%d", &pre[i]);

    pc = 0;
    int ok = build(0, N - 1, 0);
    if (!ok) {
        pc = 0;
        ok = build(0, N - 1, 1);
    }
    if (!ok) {
        printf("NO\n");
        return 0;
    }
    printf("YES\n");
    for (int i = 0; i < pc; ++i) {
        if (i) putchar(' ');
        printf("%d", post[i]);
    }
    putchar('\n');
    return 0;
}
