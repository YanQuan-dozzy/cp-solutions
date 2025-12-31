/* L2-006 树的遍历：由后序 + 中序建树，层序输出 */
#include <stdio.h>

static int post[35], ino[35];
static int lc[35], rc[35], val[35];
static int nn;
static int n;

static int build(int pl, int pr, int il, int ir) {
    if (pl > pr) return -1;
    int root = post[pr];
    int k = il;
    while (ino[k] != root) k++;
    int leftLen = k - il;
    int id = nn++;
    val[id] = root;
    lc[id] = build(pl, pl + leftLen - 1, il, k - 1);
    rc[id] = build(pl + leftLen, pr - 1, k + 1, ir);
    return id;
}

int main(void) {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i) scanf("%d", &post[i]);
    for (int i = 0; i < n; ++i) scanf("%d", &ino[i]);

    nn = 0;
    int root = build(0, n - 1, 0, n - 1);

    int q[40], qh = 0, qt = 0;
    q[qt++] = root;
    int first = 1;
    while (qh < qt) {
        int u = q[qh++];
        if (u < 0) continue;
        if (!first) putchar(' ');
        first = 0;
        printf("%d", val[u]);
        if (lc[u] >= 0) q[qt++] = lc[u];
        if (rc[u] >= 0) q[qt++] = rc[u];
    }
    putchar('\n');
    return 0;
}
