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

    int *cstart = (int *)malloc(sizeof(int) * ((size_t)N + 2));
    int *indeg = (int *)calloc((size_t)N + 1, sizeof(int));
    int *dist = (int *)malloc(sizeof(int) * ((size_t)N + 1));
    int *queue = (int *)malloc(sizeof(int) * ((size_t)N + 1));

    int cap = 1024, tot = 0;
    int *child = (int *)malloc(sizeof(int) * (size_t)cap);

    for (int i = 1; i <= N; ++i) {
        cstart[i] = tot;
        int K = (int)readInt();
        if (tot + K > cap) {
            while (tot + K > cap) cap *= 2;
            child = (int *)realloc(child, sizeof(int) * (size_t)cap);
        }
        for (int j = 0; j < K; ++j) {
            int v = (int)readInt();
            child[tot++] = v;
            ++indeg[v];
        }
    }
    cstart[N + 1] = tot;

    int root = -1;
    for (int i = 1; i <= N; ++i)
        if (indeg[i] == 0) { root = i; break; }
    if (root == -1) root = 1;

    for (int i = 0; i <= N; ++i) dist[i] = -1;
    int qh = 0, qt = 0;
    dist[root] = 0;
    queue[qt++] = root;
    int answer = root;
    while (qh < qt) {
        int u = queue[qh++];
        for (int t = cstart[u]; t < cstart[u + 1]; ++t) {
            int v = child[t];
            dist[v] = dist[u] + 1;
            if (dist[v] > dist[answer]) answer = v;
            queue[qt++] = v;
        }
    }
    printf("%d\n", answer);
    free(cstart); free(indeg); free(dist); free(queue); free(child);
    return 0;
}
