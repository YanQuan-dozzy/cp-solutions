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
    int k = (int)readInt();
    if (n <= 0) return 0;

    int *a = (int *)malloc(sizeof(int) * (size_t)n);
    int *st = (int *)malloc(sizeof(int) * ((size_t)m + 1));

    while (k-- > 0) {
        for (int i = 0; i < n; ++i) a[i] = (int)readInt();
        int top = 0, nxt = 1, ok = 1;
        for (int i = 0; i < n; ++i) {
            int v = a[i];
            if (v == nxt) {
                ++nxt;
                while (top > 0 && st[top - 1] == nxt) { --top; ++nxt; }
            } else {
                if (top >= m) { ok = 0; break; }
                st[top++] = v;
            }
        }
        puts((ok && nxt == n + 1) ? "YES" : "NO");
    }
    free(a); free(st);
    return 0;
}
