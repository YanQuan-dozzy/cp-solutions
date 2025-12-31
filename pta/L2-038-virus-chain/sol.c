#include <stdio.h>
#include <stdlib.h>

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

int main(void) {
    int n = (int)readInt();
    if (n <= 0) return 0;

    int *cstart = (int *)malloc(sizeof(int) * ((size_t)n + 2));
    int *indeg = (int *)calloc((size_t)n + 1, sizeof(int));
    int cap = 1024, tot = 0;
    int *child = (int *)malloc(sizeof(int) * (size_t)cap);

    for (int i = 0; i < n; ++i) {
        cstart[i] = tot;
        int k = (int)readInt();
        if (tot + k > cap) {
            while (tot + k > cap) cap *= 2;
            child = (int *)realloc(child, sizeof(int) * (size_t)cap);
        }
        for (int j = 0; j < k; ++j) {
            int v = (int)readInt();
            child[tot++] = v;
            ++indeg[v];
        }
    }
    cstart[n] = tot;

    int root = 0;
    for (int i = 0; i < n; ++i)
        if (indeg[i] == 0) { root = i; break; }

    int *order = (int *)malloc(sizeof(int) * ((size_t)n + 1));
    int *st = (int *)malloc(sizeof(int) * ((size_t)n + 1));
    int ocnt = 0, sp = 0;
    st[sp++] = root;
    while (sp > 0) {
        int u = st[--sp];
        order[ocnt++] = u;
        for (int t = cstart[u]; t < cstart[u + 1]; ++t) st[sp++] = child[t];
    }

    int *h = (int *)malloc(sizeof(int) * ((size_t)n + 1));
    int *nxtp = (int *)malloc(sizeof(int) * ((size_t)n + 1));
    for (int i = 0; i <= n; ++i) { h[i] = 1; nxtp[i] = -1; }

    for (int idx = ocnt - 1; idx >= 0; --idx) {
        int u = order[idx];
        int bestH = 0, bestV = -1;
        for (int t = cstart[u]; t < cstart[u + 1]; ++t) {
            int v = child[t];
            if (h[v] > bestH || (h[v] == bestH && v < bestV)) { bestH = h[v]; bestV = v; }
        }
        h[u] = bestH + 1;
        nxtp[u] = bestV;
    }

    printf("%d\n", h[root]);
    int first = 1;
    for (int u = root; u != -1; u = nxtp[u]) {
        if (!first) putchar(' ');
        printf("%d", u);
        first = 0;
    }
    putchar('\n');
    return 0;
}
