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
    int N = (int)readInt();
    if (N <= 0) return 0;

    int *head = (int *)malloc(sizeof(int) * ((size_t)N + 1));
    int *nxt = (int *)malloc(sizeof(int) * ((size_t)N + 1));
    int *depth = (int *)calloc((size_t)N + 1, sizeof(int));
    int *queue = (int *)malloc(sizeof(int) * ((size_t)N + 1));
    int *roots = (int *)malloc(sizeof(int) * ((size_t)N + 1));
    for (int i = 1; i <= N; ++i) head[i] = -1;

    int nroots = 0;
    for (int i = 1; i <= N; ++i) {
        int parent = (int)readInt();
        if (parent == -1) {
            roots[nroots++] = i;
        } else {
            nxt[i] = head[parent];
            head[parent] = i;
        }
    }

    int qh = 0, qt = 0;
    for (int i = 0; i < nroots; ++i) {
        depth[roots[i]] = 1;
        queue[qt++] = roots[i];
    }
    while (qh < qt) {
        int u = queue[qh++];
        for (int v = head[u]; v != -1; v = nxt[v]) {
            depth[v] = depth[u] + 1;
            queue[qt++] = v;
        }
    }

    int maxDepth = 0;
    for (int i = 1; i <= N; ++i)
        if (depth[i] > maxDepth) maxDepth = depth[i];

    printf("%d\n", maxDepth);
    int first = 1;
    for (int i = 1; i <= N; ++i) {
        if (depth[i] != maxDepth) continue;
        if (!first) putchar(' ');
        printf("%d", i);
        first = 0;
    }
    putchar('\n');
    free(head); free(nxt); free(depth); free(queue); free(roots);
    return 0;
}
