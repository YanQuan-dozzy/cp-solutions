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

#define INF 4000000000000000000LL

int main(void) {
    int N = (int)readInt();
    int M = (int)readInt();
    if (N <= 0) return 0;

    size_t side = (size_t)N + 1;
    long long *cost = (long long *)malloc(sizeof(long long) * side * side);
    for (size_t i = 0; i < side * side; ++i) cost[i] = INF;

    for (int i = 0; i < M; ++i) {
        int u = (int)readInt();
        int v = (int)readInt();
        long long c = readInt();
        if (c < cost[(size_t)u * side + v]) {
            cost[(size_t)u * side + v] = c;
            cost[(size_t)v * side + u] = c;
        }
    }

    int K = (int)readInt();
    int validCnt = 0, bestIdx = -1;
    long long bestCost = INF;

    int *v = (int *)malloc(sizeof(int) * 1005);
    char *seen = (char *)malloc((size_t)N + 1);

    for (int idx = 1; idx <= K; ++idx) {
        int cnt = (int)readInt();
        for (int i = 0; i < cnt; ++i) v[i] = (int)readInt();

        int ok = (cnt == N);
        if (ok) {
            for (int i = 1; i <= N; ++i) seen[i] = 0;
            for (int i = 0; i < cnt; ++i) {
                int x = v[i];
                if (x < 1 || x > N || seen[x]) { ok = 0; break; }
                seen[x] = 1;
            }
        }
        long long sum = 0;
        if (ok) {
            int prev = 0;
            for (int i = 0; i < cnt; ++i) {
                long long c = cost[(size_t)prev * side + v[i]];
                if (c == INF) { ok = 0; break; }
                sum += c;
                prev = v[i];
            }
            if (ok) {
                long long c = cost[(size_t)prev * side + 0];
                if (c == INF) ok = 0;
                else sum += c;
            }
        }
        if (ok) {
            ++validCnt;
            if (sum < bestCost) { bestCost = sum; bestIdx = idx; }
        }
    }
    printf("%d\n", validCnt);
    printf("%d %lld\n", bestIdx, bestCost);
    return 0;
}
