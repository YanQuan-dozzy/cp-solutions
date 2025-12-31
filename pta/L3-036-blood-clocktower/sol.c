#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

/* L3-036 血染钟楼 —— 与 sol.cpp 同算法：并查集填 rmin/lmax、迭代线段树 + 吉司机线段树、二维数点 */

#define MODV 998244353ULL

static char *ibuf;
static size_t ipos = 0, ilen = 0;

static inline int gc(void)
{
    if (ipos == ilen) {
        ilen = fread(ibuf, 1, 1 << 20, stdin);
        ipos = 0;
        if (ilen == 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline int readInt(void)
{
    int c = gc();
    while (c <= ' ') { if (c == -1) return 0; c = gc(); }
    int x = 0;
    while (c > ' ') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

/* ---------------- 并查集 ---------------- */
static inline int dsuFind(int *p, int x)
{
    int r = x;
    while (p[r] != r) r = p[r];
    while (p[x] != r) { int nx = p[x]; p[x] = r; x = nx; }
    return r;
}

/* ---------------- CSR 桶 ---------------- */
typedef struct {
    int n, m;
    int *ls, *rs, *hl, *nl, *hr, *nr;
} Ctx;

static Ctx make_ctx(int n, const int *ls, const int *rs, int m)
{
    Ctx cx;
    cx.n = n; cx.m = m;
    cx.ls = (int *)malloc(sizeof(int) * (size_t)m);
    cx.rs = (int *)malloc(sizeof(int) * (size_t)m);
    cx.hl = (int *)malloc(sizeof(int) * (size_t)(n + 2));
    cx.nl = (int *)malloc(sizeof(int) * (size_t)m);
    cx.hr = (int *)malloc(sizeof(int) * (size_t)(n + 2));
    cx.nr = (int *)malloc(sizeof(int) * (size_t)m);
    memcpy(cx.ls, ls, sizeof(int) * (size_t)m);
    memcpy(cx.rs, rs, sizeof(int) * (size_t)m);
    for (int i = 0; i <= n + 1; ++i) { cx.hl[i] = -1; cx.hr[i] = -1; }
    for (int i = 0; i < m; ++i) {
        cx.nl[i] = cx.hl[ls[i]];
        cx.hl[ls[i]] = i;
        cx.nr[i] = cx.hr[rs[i]];
        cx.hr[rs[i]] = i;
    }
    return cx;
}

static void free_ctx(Ctx *cx)
{
    free(cx->ls); free(cx->rs); free(cx->hl); free(cx->nl); free(cx->hr); free(cx->nr);
}

/* 含 p 的区间的最小右端点 */
static int *compute_rmin(const Ctx *cx)
{
    int n = cx->n, inf = n + 1;
    int *rmin = (int *)malloc(sizeof(int) * (size_t)(n + 2));
    for (int i = 0; i <= n + 1; ++i) rmin[i] = inf;
    int *p = (int *)malloc(sizeof(int) * (size_t)(n + 2));
    for (int i = 0; i <= n + 1; ++i) p[i] = i;
    for (int r = 1; r <= n; ++r) {
        for (int j = cx->hr[r]; j >= 0; j = cx->nr[j]) {
            int l = cx->ls[j];
            int cur = dsuFind(p, l);
            while (cur <= r) {
                rmin[cur] = r;
                int q = dsuFind(p, cur + 1);
                p[cur] = q;
                cur = q;
            }
        }
    }
    free(p);
    return rmin;
}

/* 含 p 的区间的最大左端点 */
static int *compute_lmax(const Ctx *cx)
{
    int n = cx->n;
    int *lmax = (int *)calloc((size_t)(n + 2), sizeof(int));
    int *p = (int *)malloc(sizeof(int) * (size_t)(n + 2));
    for (int i = 0; i <= n + 1; ++i) p[i] = i;
    for (int l = n; l >= 1; --l) {
        for (int j = cx->hl[l]; j >= 0; j = cx->nl[j]) {
            int r = cx->rs[j];
            int cur = dsuFind(p, l);
            while (cur <= r) {
                lmax[cur] = l;
                int q = dsuFind(p, cur + 1);
                p[cur] = q;
                cur = q;
            }
        }
    }
    free(p);
    return lmax;
}

/* ---------------- 吉司机线段树：区间 chmin + 区间 max ---------------- */
static int *bmx, *bse, bsz;

static inline void b_pull(int u)
{
    int l = u << 1, r = l | 1;
    int lmx = bmx[l], rmx = bmx[r];
    bmx[u] = lmx > rmx ? lmx : rmx;
    int s;
    if (lmx > rmx)      s = bse[l] > rmx ? bse[l] : rmx;
    else if (rmx > lmx) s = bse[r] > lmx ? bse[r] : lmx;
    else                s = bse[l] > bse[r] ? bse[l] : bse[r];
    bse[u] = s;
}

static void b_chmin(int u, int l, int r, int ql, int qr, int v)
{
    int m0 = bmx[u];
    if (qr < l || r < ql || v >= m0) return;
    if (ql <= l && r <= qr && v > bse[u]) { bmx[u] = v; return; }
    int lc = u << 1, rc = lc | 1;
    if (bmx[lc] > m0) bmx[lc] = m0;
    if (bmx[rc] > m0) bmx[rc] = m0;
    int m = (l + r) >> 1;
    b_chmin(lc, l, m, ql, qr, v);
    b_chmin(rc, m + 1, r, ql, qr, v);
    b_pull(u);
}

static int b_qmax(int u, int l, int r, int ql, int qr)
{
    if (qr < l || r < ql) return -1;
    int m0 = bmx[u];
    if (ql <= l && r <= qr) return m0;
    int lc = u << 1, rc = lc | 1;
    if (bmx[lc] > m0) bmx[lc] = m0;
    if (bmx[rc] > m0) bmx[rc] = m0;
    int m = (l + r) >> 1;
    int a = b_qmax(lc, l, m, ql, qr);
    int b = b_qmax(rc, m + 1, r, ql, qr);
    return a > b ? a : b;
}

/* ylim[x]：仅当 y >= ylim[x] 时 (x,y) 才可能在 Case 2 中唯一 */
static int *compute_ylim(const Ctx *cx, const int *rmin)
{
    int n = cx->n, inf = n + 1;
    const int *ls = cx->ls, *rs = cx->rs;
    const int *hl = cx->hl, *nl = cx->nl, *hr = cx->hr, *nr = cx->nr;

    int *pre = (int *)calloc((size_t)(n + 2), sizeof(int));
    {
        int *p = (int *)malloc(sizeof(int) * (size_t)(n + 2));
        for (int i = 0; i <= n; ++i) p[i] = i;
        for (int x = 1; x <= n; ++x) {
            for (int j = hr[x - 1]; j >= 0; j = nr[j]) {
                int l = ls[j];
                int cur = dsuFind(p, rs[j]);
                while (cur >= l) {
                    int q = dsuFind(p, cur - 1);
                    p[cur] = q;
                    cur = q;
                }
            }
            pre[x] = (x >= 2) ? dsuFind(p, x - 1) : 0;
        }
        free(p);
    }

    int *cond_a = (int *)malloc(sizeof(int) * (size_t)(n + 2));
    int *cond_b = (int *)malloc(sizeof(int) * (size_t)(n + 2));
    for (int i = 0; i <= n + 1; ++i) { cond_a[i] = inf; cond_b[i] = 1; }
    {
        int sz = 1;
        while (sz < n) sz <<= 1;
        int *tree = (int *)malloc(sizeof(int) * (size_t)sz * 2);
        for (int i = 0; i < (sz << 1); ++i) tree[i] = INT_MAX;

        bsz = 1;
        while (bsz < n) bsz <<= 1;
        bmx = (int *)malloc(sizeof(int) * (size_t)bsz * 2);
        bse = (int *)malloc(sizeof(int) * (size_t)bsz * 2);
        for (int i = 0; i < (bsz << 1); ++i) { bmx[i] = inf; bse[i] = -1; }

        for (int x = n; x >= 1; --x) {
            for (int j = hr[x]; j >= 0; j = nr[j]) {
                int i = sz + ls[j] - 1;
                int v = rs[j];
                if (v < tree[i]) {
                    tree[i] = v;
                    i >>= 1;
                    while (i > 0) {
                        int a = tree[i << 1], b = tree[i << 1 | 1];
                        int nv = a < b ? a : b;
                        if (tree[i] == nv) break;
                        tree[i] = nv;
                        i >>= 1;
                    }
                }
            }
            if (x + 1 <= n) {
                for (int j = hl[x + 1]; j >= 0; j = nl[j])
                    b_chmin(1, 1, bsz, ls[j], rs[j], rs[j]);
            }

            if (rmin[x] == inf) continue;

            int p = pre[x];
            if (p < x) {
                int lo = p + sz, hi = x + sz;
                int res = INT_MAX;
                while (lo < hi) {
                    if (lo & 1) { if (tree[lo] < res) res = tree[lo]; ++lo; }
                    if (hi & 1) { --hi; if (tree[hi] < res) res = tree[hi]; }
                    lo >>= 1; hi >>= 1;
                }
                if (res != INT_MAX) cond_a[x] = res + 1;
            }
            if (rmin[x] == x) {
                cond_b[x] = 1;
            } else {
                int v = b_qmax(1, 1, bsz, x + 1, rmin[x]);
                cond_b[x] = (v >= inf) ? inf : v + 1;
            }
        }
        free(tree);
        free(bmx);
        free(bse);
    }

    int *ylim = (int *)malloc(sizeof(int) * (size_t)(n + 2));
    for (int x = 0; x <= n + 1; ++x) ylim[x] = inf;
    for (int x = 1; x <= n; ++x) {
        if (rmin[x] == inf) continue;
        int v = x + 1;
        if (cond_a[x] > v) v = cond_a[x];
        if (cond_b[x] > v) v = cond_b[x];
        ylim[x] = (v > n) ? inf : v;
    }
    free(pre);
    free(cond_a);
    free(cond_b);
    return ylim;
}

/* ---------------- 树状数组 ---------------- */
static inline void bitAdd(int *t, int n, int i, int v)
{
    for (; i <= n; i += i & -i) t[i] += v;
}

static int bitKth(const int *t, int n, int k)
{
    int step = 1;
    while ((step << 1) <= n) step <<= 1;
    int idx = 0;
    for (; step; step >>= 1)
        if (idx + step <= n && t[idx + step] < k) { idx += step; k -= t[idx]; }
    return idx + 1;
}

static int cmp_u64(const void *a, const void *b)
{
    unsigned long long x = *(const unsigned long long *)a, y = *(const unsigned long long *)b;
    return x < y ? -1 : (x > y ? 1 : 0);
}

int main(void)
{
    ibuf = (char *)malloc(1 << 20);
    int t = readInt();

    int *ls = NULL, *rs = NULL, *ls2 = NULL, *rs2 = NULL, *rmin2 = NULL, *xlim = NULL;
    unsigned long long *c1 = NULL;

    for (int tc = 0; tc < t; ++tc) {
        int n = readInt(), m = readInt();
        ls = (int *)malloc(sizeof(int) * (size_t)m);
        rs = (int *)malloc(sizeof(int) * (size_t)m);
        ls2 = (int *)malloc(sizeof(int) * (size_t)m);
        rs2 = (int *)malloc(sizeof(int) * (size_t)m);
        for (int i = 0; i < m; ++i) { ls[i] = readInt(); rs[i] = readInt(); }

        Ctx cx = make_ctx(n, ls, rs, m);
        int *rmin = compute_rmin(&cx);
        int *lmax = compute_lmax(&cx);
        int *ylim = compute_ylim(&cx, rmin);

        for (int i = 0; i < m; ++i) { ls2[i] = n + 1 - rs[i]; rs2[i] = n + 1 - ls[i]; }
        Ctx cx2 = make_ctx(n, ls2, rs2, m);
        rmin2 = (int *)malloc(sizeof(int) * (size_t)(n + 2));
        for (int i = 0; i <= n + 1; ++i) rmin2[i] = n + 1;
        for (int y = 1; y <= n; ++y)
            if (lmax[y] > 0) rmin2[n + 1 - y] = n + 1 - lmax[y];
        int *ylim2 = compute_ylim(&cx2, rmin2);
        xlim = (int *)calloc((size_t)(n + 2), sizeof(int));
        for (int y = 1; y <= n; ++y) {
            int v = ylim2[n + 1 - y];
            xlim[y] = (v > n) ? 0 : n + 1 - v;
        }

        /* Case 1 */
        c1 = (unsigned long long *)malloc(sizeof(unsigned long long) * (size_t)n);
        int c1n = 0;
        {
            int *diff = (int *)calloc((size_t)(n + 2), sizeof(int));
            int *addHead = (int *)malloc(sizeof(int) * (size_t)(n + 2));
            int *addNxt = (int *)malloc(sizeof(int) * (size_t)(n + 1));
            int *remHead = (int *)malloc(sizeof(int) * (size_t)(n + 2));
            int *remNxt = (int *)malloc(sizeof(int) * (size_t)(n + 1));
            for (int i = 0; i <= n + 1; ++i) { addHead[i] = -1; remHead[i] = -1; }
            for (int i = 0; i <= n; ++i) { addNxt[i] = -1; remNxt[i] = -1; }
            for (int p = 1; p <= n; ++p) {
                int lo = lmax[p] > 1 ? lmax[p] : 1;
                int hi = rmin[p] < n ? rmin[p] : n;
                if (lo <= hi) {
                    ++diff[lo];
                    --diff[hi + 1];
                    addNxt[p] = addHead[lo];
                    addHead[lo] = p;
                    remNxt[p] = remHead[hi + 1];
                    remHead[hi + 1] = p;
                }
            }
            int *bit = (int *)calloc((size_t)(n + 2), sizeof(int));
            int cur = 0;
            for (int i = 1; i <= n; ++i) {
                cur += diff[i];
                for (int p = remHead[i]; p >= 0; p = remNxt[p]) bitAdd(bit, n, p, -1);
                for (int p = addHead[i]; p >= 0; p = addNxt[p]) bitAdd(bit, n, p, 1);
                if (cur == 2) {
                    int a = bitKth(bit, n, 1), b = bitKth(bit, n, 2);
                    if (a > b) { int tmp = a; a = b; b = tmp; }
                    c1[c1n++] = ((unsigned long long)a << 20) | (unsigned)b;
                }
            }
            qsort(c1, (size_t)c1n, sizeof(unsigned long long), cmp_u64);
            int w = 0;
            for (int i = 0; i < c1n; ++i)
                if (w == 0 || c1[i] != c1[w - 1]) c1[w++] = c1[i];
            c1n = w;
            free(diff); free(addHead); free(addNxt); free(remHead); free(remNxt); free(bit);
        }

        /* Case 2：二维数点 */
        int *cnt = (int *)calloc((size_t)(n + 2), sizeof(int));
        for (int x = 1; x <= n; ++x)
            if (ylim[x] <= n) ++cnt[ylim[x]];
        int *posArr = (int *)malloc(sizeof(int) * (size_t)(n + 2));
        {
            int acc = 0;
            for (int v = 1; v <= n; ++v) { posArr[v] = acc; acc += cnt[v]; }
        }
        int *orderArr = (int *)malloc(sizeof(int) * (size_t)(n > 0 ? n : 1));
        int *fillPos = (int *)malloc(sizeof(int) * (size_t)(n + 2));
        memcpy(fillPos, posArr, sizeof(int) * (size_t)(n + 2));
        for (int x = 1; x <= n; ++x)
            if (ylim[x] <= n) orderArr[fillPos[ylim[x]]++] = x;

        int *bit2 = (int *)calloc((size_t)(n + 2), sizeof(int));
        unsigned long long ans = 0;
        for (int y = 1; y <= n; ++y) {
            for (int k = posArr[y]; k < posArr[y] + cnt[y]; ++k)
                for (int i = orderArr[k]; i <= n; i += i & -i) ++bit2[i];
            int ub = xlim[y] < y - 1 ? xlim[y] : y - 1;
            for (int i = ub; i > 0; i &= i - 1) ans += (unsigned)bit2[i];
        }

        for (int k = 0; k < c1n; ++k) {
            int a = (int)(c1[k] >> 20);
            int b = (int)(c1[k] & ((1ULL << 20) - 1));
            if (!(b >= ylim[a] && a <= xlim[b])) ++ans;
        }

        printf("%llu\n", ans % MODV);

        free(cnt); free(posArr); free(orderArr); free(fillPos); free(bit2);
        free(c1);
        free(xlim); free(ylim2); free(rmin2);
        free(rmin); free(lmax); free(ylim);
        free_ctx(&cx); free_ctx(&cx2);
        free(ls); free(rs); free(ls2); free(rs2);
    }
    return 0;
}
