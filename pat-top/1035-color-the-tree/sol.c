#include <stdio.h>
#include <string.h>

/* 1035: 后序还原 BST + 黑高集合（位掩码）树形 DP */

static int n;
static int post[35];
static int lc[35], rc[35];
static int Bmask[35], Rmask[35];
static char ok;

static int cnt_;

static int build(int l, int r) {
    if (l > r) return -1;
    int root = post[r];
    int i = l;
    while (i < r && post[i] < root) ++i;
    for (int k = i; k < r; ++k)
        if (post[k] < root) ok = 0;
    int me = cnt_++;
    lc[me] = build(l, i - 1);
    rc[me] = build(i, r - 1);
    return me;
}

static void dfs(int u) {
    int l = lc[u], r = rc[u];
    if (l >= 0) dfs(l);
    if (r >= 0) dfs(r);

    int anyL, anyR, blackL, blackR;
    if (l < 0) { anyL = 1 << 1; blackL = 1 << 1; }
    else { anyL = Bmask[l] | Rmask[l]; blackL = Bmask[l]; }
    if (r < 0) { anyR = 1 << 1; blackR = 1 << 1; }
    else { anyR = Bmask[r] | Rmask[r]; blackR = Bmask[r]; }

    Bmask[u] = (anyL & anyR) << 1;
    Rmask[u] = blackL & blackR;
}

int main(void) {
    int K;
    if (scanf("%d", &K) != 1) return 0;
    while (K--) {
        scanf("%d", &n);
        for (int i = 0; i < n; ++i) scanf("%d", &post[i]);
        ok = 1;
        cnt_ = 0;
        int root = build(0, n - 1);
        if (!ok) { printf("No\n"); continue; }
        memset(Bmask, 0, sizeof Bmask);
        memset(Rmask, 0, sizeof Rmask);
        dfs(root);
        printf(Bmask[root] ? "Yes\n" : "No\n");
    }
    return 0;
}
