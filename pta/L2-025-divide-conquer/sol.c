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
    int m = (int)readInt();
    if (n <= 0) return 0;

    int *eu = (int *)malloc(sizeof(int) * (size_t)(m > 0 ? m : 1));
    int *ev = (int *)malloc(sizeof(int) * (size_t)(m > 0 ? m : 1));
    for (int i = 0; i < m; ++i) {
        eu[i] = (int)readInt();
        ev[i] = (int)readInt();
    }

    char *dead = (char *)calloc((size_t)n + 1, 1);
    int *cities = (int *)malloc(sizeof(int) * ((size_t)n + 1));

    int k = (int)readInt();
    while (k-- > 0) {
        int np = (int)readInt();
        for (int i = 0; i < np; ++i) {
            cities[i] = (int)readInt();
            dead[cities[i]] = 1;
        }
        int ok = 1;
        for (int i = 0; i < m; ++i) {
            if (!dead[eu[i]] && !dead[ev[i]]) { ok = 0; break; }
        }
        puts(ok ? "YES" : "NO");
        for (int i = 0; i < np; ++i) dead[cities[i]] = 0;
    }
    free(eu); free(ev); free(dead); free(cities);
    return 0;
}
