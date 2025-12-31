#include <stdio.h>
#include <stdlib.h>

static int N, M;
static int *seq;
static unsigned long long *hv;
static int *gcount, *grow;

static char ibuf[1 << 16];
static int ipos = 0, ilen = 0;
static int gc(void) {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof ibuf, stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}
static long long readInt(void) {
    int c = gc();
    while (c != -1 && c != '-' && (c < '0' || c > '9')) c = gc();
    int neg = 0;
    if (c == '-') { neg = 1; c = gc(); }
    long long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return neg ? -x : x;
}

static char obuf[1 << 20];
static int opos = 0;
static void wch(char c) {
    if (opos == (int)sizeof obuf) { fwrite(obuf, 1, (size_t)opos, stdout); opos = 0; }
    obuf[opos++] = c;
}
static void wint(long long x) {
    if (x < 0) { wch('-'); x = -x; }
    char t[24];
    int n = 0;
    if (x == 0) { wch('0'); return; }
    while (x) { t[n++] = (char)('0' + x % 10); x /= 10; }
    while (n) wch(t[--n]);
}
static void flushOut(void) {
    if (opos) fwrite(obuf, 1, (size_t)opos, stdout);
    opos = 0;
}

/* 行内容比较：先比哈希，再逐元素比较 */
static int rowCmp(int a, int b) {
    if (hv[a] != hv[b]) return hv[a] < hv[b] ? -1 : 1;
    const int *p = seq + (size_t)a * M;
    const int *q = seq + (size_t)b * M;
    for (int k = 0; k < M; ++k)
        if (p[k] != q[k]) return p[k] < q[k] ? -1 : 1;
    return 0;
}

/* 字典序比较两行（分组排序用） */
static int seqLexCmp(int a, int b) {
    const int *p = seq + (size_t)a * M;
    const int *q = seq + (size_t)b * M;
    for (int k = 0; k < M; ++k)
        if (p[k] != q[k]) return p[k] < q[k] ? -1 : 1;
    return 0;
}

static int cmpRowIdx(const void *pa, const void *pb) {
    return rowCmp(*(const int *)pa, *(const int *)pb);
}

static int cmpGroup(const void *pa, const void *pb) {
    int a = *(const int *)pa, b = *(const int *)pb;
    if (gcount[a] != gcount[b]) return gcount[b] - gcount[a];
    return seqLexCmp(grow[a], grow[b]);
}

int main(void) {
    N = (int)readInt();
    M = (int)readInt();
    if (N <= 0) return 0;

    seq = (int *)malloc(sizeof(int) * (size_t)N * (size_t)M);
    hv = (unsigned long long *)malloc(sizeof(unsigned long long) * (size_t)N);
    int *idx = (int *)malloc(sizeof(int) * (size_t)N);

    for (int i = 0; i < N; ++i) {
        unsigned long long h = 1469598103934665603ULL;
        for (int j = 0; j < M; ++j) {
            int v = (int)readInt();
            seq[(size_t)i * M + j] = v;
            h ^= (unsigned long long)(unsigned int)v + 0x9e3779b97f4a7c15ULL;
            h *= 1099511628211ULL;
            h ^= h >> 29;
        }
        hv[i] = h;
        idx[i] = i;
    }

    qsort(idx, (size_t)N, sizeof(int), cmpRowIdx);

    gcount = (int *)malloc(sizeof(int) * (size_t)N);
    grow = (int *)malloc(sizeof(int) * (size_t)N);
    int G = 0;
    for (int i = 0; i < N; ++i) {
        if (G == 0 || rowCmp(grow[G - 1], idx[i]) != 0) {
            grow[G] = idx[i];
            gcount[G] = 1;
            ++G;
        } else {
            ++gcount[G - 1];
        }
    }

    int *gidx = (int *)malloc(sizeof(int) * (size_t)G);
    for (int i = 0; i < G; ++i) gidx[i] = i;
    qsort(gidx, (size_t)G, sizeof(int), cmpGroup);

    wint(G);
    wch('\n');
    for (int i = 0; i < G; ++i) {
        int g = gidx[i];
        wint(gcount[g]);
        const int *p = seq + (size_t)grow[g] * M;
        for (int k = 0; k < M; ++k) { wch(' '); wint(p[k]); }
        wch('\n');
    }
    flushOut();
    return 0;
}
