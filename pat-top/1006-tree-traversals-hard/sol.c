#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 1006: 残缺三序还原二叉树。递归回溯 + 前缀和判定。 */

int n;
int In[105], Pre[105], Post[105];
int pIn[105][105], pPre[105][105], pPost[105][105];

static int cIn(int v, int l, int r) { return (l > r) ? 0 : pIn[v][r + 1] - pIn[v][l]; }
static int cPre(int v, int l, int r) { return (l > r) ? 0 : pPre[v][r + 1] - pPre[v][l]; }
static int cPost(int v, int l, int r) { return (l > r) ? 0 : pPost[v][r + 1] - pPost[v][l]; }

static int splitOK(int i1, int i2, int p, int p1, int p2, int q1, int q2, int v) {
    int k = p - i1;
    for (int x = 1; x <= n; ++x) {
        int L = cIn(x, i1, p - 1) + cPre(x, p1 + 1, p1 + k) + cPost(x, q1, q1 + k - 1);
        int R = cIn(x, p + 1, i2) + cPre(x, p1 + k + 1, p2) + cPost(x, q1 + k, q2 - 1);
        if (L && R) return 0;
        if (v && x == v && (L || R)) return 0;
    }
    return 1;
}

/* -3 无解 / -2 不唯一 / >=0 唯一解的自由节点数 */
static int rec(int i1, int i2, int p1, int p2, int q1, int q2) {
    if (i2 - i1 + 1 == 0) return 0;
    if (Pre[p1] && Post[q2] && Pre[p1] != Post[q2]) return -3;
    int found = -1;
    for (int p = i1; p <= i2; ++p) {
        int v = In[p];
        if (!v) v = Pre[p1] ? Pre[p1] : Post[q2];
        if (Pre[p1] && Pre[p1] != v) continue;
        if (Post[q2] && Post[q2] != v) continue;
        if (!splitOK(i1, i2, p, p1, p2, q1, q2, v)) continue;
        int k = p - i1;
        int mL = rec(i1, p - 1, p1 + 1, p1 + k, q1, q1 + k - 1);
        if (mL == -3) continue;
        int mR = rec(p + 1, i2, p1 + k + 1, p2, q1 + k, q2 - 1);
        if (mR == -3) continue;
        if (mL == -2 || mR == -2) return -2;
        if (found >= 0) return -2;
        found = mL + mR + (v ? 0 : 1);
    }
    return (found < 0) ? -3 : found;
}

int lc[105], rc[105], val[105], nodeCnt;

static int build(int i1, int i2, int p1, int p2, int q1, int q2) {
    if (i2 - i1 + 1 == 0) return -1;
    for (int p = i1; p <= i2; ++p) {
        int v = In[p];
        if (!v) v = Pre[p1] ? Pre[p1] : Post[q2];
        if (Pre[p1] && Pre[p1] != v) continue;
        if (Post[q2] && Post[q2] != v) continue;
        if (!splitOK(i1, i2, p, p1, p2, q1, q2, v)) continue;
        int k = p - i1;
        int me = nodeCnt;
        lc[me] = rc[me] = -1; val[me] = v; ++nodeCnt;
        int idL = build(i1, p - 1, p1 + 1, p1 + k, q1, q1 + k - 1);
        int okL = (p - 1 < i1) || idL != -1;
        int idR = -1, okR = 1;
        if (okL) {
            idR = build(p + 1, i2, p1 + k + 1, p2, q1 + k, q2 - 1);
            okR = (p + 1 > i2) || idR != -1;
        }
        if (okL && okR) { lc[me] = idL; rc[me] = idR; return me; }
        nodeCnt = me;
    }
    return -1;
}

static int a1[105], a2[105], a3[105], a4[105], n1, n2, n3, n4;

static void f1(int u) { if (u < 0) return; f1(lc[u]); a1[n1++] = val[u]; f1(rc[u]); }
static void f2(int u) { if (u < 0) return; a2[n2++] = val[u]; f2(lc[u]); f2(rc[u]); }
static void f3(int u) { if (u < 0) return; f3(lc[u]); f3(rc[u]); a3[n3++] = val[u]; }

static void pr(const int* a, int len) {
    for (int i = 0; i < len; ++i) printf(i ? " %d" : "%d", a[i]);
    printf("\n");
}

static int rd(void) {
    char t[16];
    scanf("%s", t);
    return (t[0] == '-' && t[1] == 0) ? 0 : atoi(t);
}

int main(void) {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i) In[i] = rd();
    for (int i = 0; i < n; ++i) Pre[i] = rd();
    for (int i = 0; i < n; ++i) Post[i] = rd();

    for (int v = 1; v <= n; ++v) {
        pIn[v][0] = pPre[v][0] = pPost[v][0] = 0;
        for (int i = 0; i < n; ++i) {
            pIn[v][i + 1] = pIn[v][i] + (In[i] == v);
            pPre[v][i + 1] = pPre[v][i] + (Pre[i] == v);
            pPost[v][i + 1] = pPost[v][i] + (Post[i] == v);
        }
    }

    int r = rec(0, n - 1, 0, n - 1, 0, n - 1);
    if (r != 0 && r != 1) { printf("Impossible\n"); return 0; }

    nodeCnt = 0;
    int root = build(0, n - 1, 0, n - 1, 0, n - 1);
    if (root < 0) { printf("Impossible\n"); return 0; }

    char usedV[105] = {0};
    for (int i = 0; i < nodeCnt; ++i)
        if (val[i]) usedV[val[i]] = 1;
    int last = 0;
    for (int v = 1; v <= n; ++v)
        if (!usedV[v]) last = v;
    for (int i = 0; i < nodeCnt; ++i)
        if (!val[i]) val[i] = last;

    n1 = n2 = n3 = n4 = 0;
    f1(root); f2(root); f3(root);

    /* 层序 BFS */
    static int q[105];
    int h = 0, t = 0;
    q[t++] = root;
    while (h < t) {
        int u = q[h++];
        a4[n4++] = val[u];
        if (lc[u] >= 0) q[t++] = lc[u];
        if (rc[u] >= 0) q[t++] = rc[u];
    }

    pr(a1, n1); pr(a2, n2); pr(a3, n3); pr(a4, n4);
    return 0;
}
