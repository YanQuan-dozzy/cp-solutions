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

static int cmpInt(const void *pa, const void *pb) {
    int a = *(const int *)pa, b = *(const int *)pb;
    return (a > b) - (a < b);
}

int main(void) {
    int v = (int)readInt();
    int e = (int)readInt();
    int k = (int)readInt();
    if (v <= 0) return 0;

    int *eu = (int *)malloc(sizeof(int) * (size_t)(e > 0 ? e : 1));
    int *ev = (int *)malloc(sizeof(int) * (size_t)(e > 0 ? e : 1));
    for (int i = 0; i < e; ++i) {
        eu[i] = (int)readInt();
        ev[i] = (int)readInt();
    }

    int colcap = v + 1;
    int *col = (int *)malloc(sizeof(int) * (size_t)colcap);
    int *tmp = (int *)malloc(sizeof(int) * (size_t)colcap);

    int n = (int)readInt();
    while (n-- > 0) {
        for (int i = 1; i <= v; ++i) { col[i] = (int)readInt(); tmp[i] = col[i]; }
        qsort(tmp + 1, v, sizeof(int), cmpInt);
        int used = 1;
        for (int i = 2; i <= v; ++i)
            if (tmp[i] != tmp[i - 1]) ++used;
        int ok = (used == k);
        if (ok) {
            for (int i = 0; i < e; ++i)
                if (col[eu[i]] == col[ev[i]]) { ok = 0; break; }
        }
        puts(ok ? "Yes" : "No");
    }
    free(eu); free(ev); free(col); free(tmp);
    return 0;
}
