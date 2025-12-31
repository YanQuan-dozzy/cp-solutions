#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
/* 返回 0 成功；1 表示输入已结束 */
static int readIntSafe(long long *out) {
    int c = gc();
    while (c != -1 && c != '-' && (c < '0' || c > '9')) c = gc();
    if (c == -1) return 1;
    int neg = 0;
    if (c == '-') { neg = 1; c = gc(); if (c == -1) return 1; }
    long long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    *out = neg ? -x : x;
    return 0;
}
static long long readInt(void) {
    long long x = 0;
    readIntSafe(&x);
    return x;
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
    int M = (int)readInt();
    int Smax = (int)readInt();
    if (N <= 0 || M <= 0) return 0;

    char *tracks = (char *)malloc((size_t)N * (size_t)M + 2);
    for (int i = 0; i < N; ++i) readWord(tracks + (size_t)i * M, M + 1);

    int *ptr = (int *)calloc((size_t)N, sizeof(int));
    char *basket = (char *)malloc((size_t)Smax + 2);
    int blen = 0;

    size_t acap = 1024, alen = 0;
    char *answer = (char *)malloc(acap);

    long long btn;
    while (readIntSafe(&btn) == 0) {
        if (btn == -1) break;
        if (btn == 0) {
            if (blen > 0) {
                if (alen + 1 >= acap) { acap *= 2; answer = (char *)realloc(answer, acap); }
                answer[alen++] = basket[--blen];
            }
        } else {
            int id = (int)btn - 1;
            if (id < 0 || id >= N) continue;
            if (ptr[id] >= M) continue;
            if (blen == Smax) {
                if (alen + 1 >= acap) { acap *= 2; answer = (char *)realloc(answer, acap); }
                answer[alen++] = basket[--blen];
            }
            basket[blen++] = tracks[(size_t)id * M + ptr[id]++];
        }
    }
    answer[alen] = '\0';
    printf("%s\n", answer);
    return 0;
}
