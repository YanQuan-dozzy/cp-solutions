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

static char obuf[1 << 16];
static int opos = 0;
static void wch(char c) {
    if (opos == (int)sizeof obuf) { fwrite(obuf, 1, (size_t)opos, stdout); opos = 0; }
    obuf[opos++] = c;
}
static void wint(int x) {
    char t[12];
    int n = 0;
    if (x == 0) { wch('0'); return; }
    while (x) { t[n++] = (char)('0' + x % 10); x /= 10; }
    while (n) wch(t[--n]);
}

int main(void) {
    int N = (int)readInt();
    int M = (int)readInt();
    if (N <= 0) return 0;

    int *start = (int *)malloc(sizeof(int) * ((size_t)N + 2));
    int cap = 1024, tot = 0;
    int *flat = (int *)malloc(sizeof(int) * (size_t)cap);

    for (int i = 0; i < N; ++i) {
        start[i] = tot;
        int k = (int)readInt();
        if (tot + k > cap) {
            while (tot + k > cap) cap *= 2;
            flat = (int *)realloc(flat, sizeof(int) * (size_t)cap);
        }
        for (int j = 0; j < k; ++j) flat[tot++] = (int)readInt() - 1;
    }
    start[N] = tot;

    int save[105];
    for (int i = 0; i < 105; ++i) save[i] = 0;
    int cur = 0;

    for (int i = 0; i < M; ++i) {
        int op = (int)readInt();
        if (op == 0) {
            int j = (int)readInt();
            cur = flat[start[cur] + j - 1];
        } else if (op == 1) {
            int j = (int)readInt();
            save[j] = cur;
            wint(cur + 1);
            wch('\n');
        } else {
            int j = (int)readInt();
            cur = save[j];
        }
    }
    wint(cur + 1);
    wch('\n');
    if (opos) fwrite(obuf, 1, (size_t)opos, stdout);
    return 0;
}
