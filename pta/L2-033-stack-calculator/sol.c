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
static int readWord(char *s, int cap) {
    int c = gc();
    while (c == ' ' || c == '\n' || c == '\r' || c == '\t') c = gc();
    int n = 0;
    while (c != -1 && c != ' ' && c != '\n' && c != '\r' && c != '\t') {
        if (n < cap - 1) s[n++] = (char)c;
        c = gc();
    }
    s[n] = '\0';
    return n;
}

int main(void) {
    int N = (int)readInt();
    if (N <= 0) return 0;

    long long *num = (long long *)malloc(sizeof(long long) * (size_t)N);
    char *op = (char *)malloc((size_t)(N > 0 ? N : 1));
    char buf[8];

    for (int i = 0; i < N; ++i) num[i] = readInt();
    for (int i = 0; i < N - 1; ++i) { readWord(buf, 8); op[i] = buf[0]; }

    int ntop = N, otop = N - 1;
    while (otop > 0) {
        long long n1 = num[--ntop];
        long long n2 = num[--ntop];
        char o = op[--otop];
        if (o == '/' && n1 == 0) {
            printf("ERROR: %lld/0\n", n2);
            return 0;
        }
        long long r;
        if (o == '+') r = n2 + n1;
        else if (o == '-') r = n2 - n1;
        else if (o == '*') r = n2 * n1;
        else r = n2 / n1;
        num[ntop++] = r;
    }
    printf("%lld\n", num[0]);
    return 0;
}
