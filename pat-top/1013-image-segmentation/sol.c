/* 1013 Image Segmentation
 * Kruskal 变体：边权升序处理，若 u、v 不同分量且 w <= min(H(Cu), H(Cv)) 则合并，
 * 其中 H(C) = Int(C) + c/|C|，Int 为分量 MST 的最大边权。
 * 分量输出按「最小顶点」升序，块内顶点升序。
 * 复杂度 O(E log E)。
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct { int u, v, w; } Edge;

static Edge *es;
static int *parent_, *sz_, *maxw_;
static int *minv, *ord;
static double *conf_;
static double c_const;

static int find_root(int x) {
    while (parent_[x] != x) {
        parent_[x] = parent_[parent_[x]];
        x = parent_[x];
    }
    return x;
}

static int cmp_edge(const void *pa, const void *pb) {
    int a = ((const Edge *)pa)->w, b = ((const Edge *)pb)->w;
    return (a > b) - (a < b);
}

static int cmp_root(const void *pa, const void *pb) {
    int a = *(const int *)pa, b = *(const int *)pb;
    if (minv[a] != minv[b]) return (minv[a] > minv[b]) - (minv[a] < minv[b]);
    return (a > b) - (a < b);
}

int main(void) {
    int nv, ne;
    if (scanf("%d %d %lf", &nv, &ne, &c_const) != 3) return 0;

    es = (Edge *)malloc(sizeof(Edge) * (size_t)(ne > 0 ? ne : 1));
    parent_ = (int *)malloc(sizeof(int) * (size_t)nv);
    sz_ = (int *)malloc(sizeof(int) * (size_t)nv);
    maxw_ = (int *)malloc(sizeof(int) * (size_t)nv);
    conf_ = (double *)malloc(sizeof(double) * (size_t)nv);
    minv = (int *)malloc(sizeof(int) * (size_t)nv);
    ord = (int *)malloc(sizeof(int) * (size_t)nv);
    if (!es || !parent_ || !sz_ || !maxw_ || !conf_ || !minv || !ord) return 0;

    for (int i = 0; i < ne; ++i) scanf("%d %d %d", &es[i].u, &es[i].v, &es[i].w);

    qsort(es, (size_t)ne, sizeof(Edge), cmp_edge);

    for (int i = 0; i < nv; ++i) {
        parent_[i] = i;
        sz_[i] = 1;
        maxw_[i] = 0;
        conf_[i] = c_const;             /* c / 1 */
    }

    for (int i = 0; i < ne; ++i) {
        int a = find_root(es[i].u), b = find_root(es[i].v);
        if (a == b) continue;
        double h = conf_[a] < conf_[b] ? conf_[a] : conf_[b];
        if ((double)es[i].w <= h) {
            if (sz_[a] < sz_[b]) { int t = a; a = b; b = t; }   /* 小的挂到大的下面 */
            parent_[b] = a;
            sz_[a] += sz_[b];
            int mw = maxw_[a];
            if (maxw_[b] > mw) mw = maxw_[b];
            if (es[i].w > mw) mw = es[i].w;
            maxw_[a] = mw;
            conf_[a] = (double)mw + c_const / (double)sz_[a];
        }
    }

    int nroot = 0;
    for (int r = 0; r < nv; ++r) {
        if (parent_[r] == r) {
            ord[nroot++] = r;
            minv[r] = nv;
        }
    }
    for (int v = 0; v < nv; ++v) {
        int r = find_root(v);
        if (v < minv[r]) minv[r] = v;
    }
    qsort(ord, (size_t)nroot, sizeof(int), cmp_root);

    /* 按根分桶（计数排序），桶内顶点自然升序 */
    int *cnt = (int *)calloc((size_t)nv, sizeof(int));
    if (!cnt) return 0;
    for (int v = 0; v < nv; ++v) ++cnt[find_root(v)];

    int *start = (int *)malloc(sizeof(int) * (size_t)(nroot + 1));
    if (!start) return 0;
    start[0] = 0;
    for (int i = 0; i < nroot; ++i) start[i + 1] = start[i] + cnt[ord[i]];

    int *buf = (int *)malloc(sizeof(int) * (size_t)nv);
    int *fill = (int *)malloc(sizeof(int) * (size_t)nroot);
    if (!buf || !fill) return 0;
    for (int i = 0; i < nroot; ++i) fill[i] = start[i];
    for (int v = 0; v < nv; ++v) {
        int r = find_root(v);
        /* 找 r 在 ord 中的位置：nroot 很小，线性即可 */
        int idx = 0;
        for (; idx < nroot; ++idx) if (ord[idx] == r) break;
        buf[fill[idx]++] = v;
    }

    for (int i = 0; i < nroot; ++i) {
        for (int k = start[i]; k < start[i + 1]; ++k) {
            if (k > start[i]) printf(" ");
            printf("%d", buf[k]);
        }
        printf("\n");
    }

    free(es); free(parent_); free(sz_); free(maxw_); free(conf_);
    free(minv); free(ord); free(cnt); free(start); free(buf); free(fill);
    return 0;
}
