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

static int n;
static char name[105][16];
static int distinct_[105], total[105], ord[105];
static int tag[1005];

static int cmpInt(const void *pa, const void *pb) {
    int a = *(const int *)pa, b = *(const int *)pb;
    return (a > b) - (a < b);
}

/* 不同标签数降序 -> 平均值 total/distinct 升序（交叉相乘避免浮点） */
static int cmpId(const void *pa, const void *pb) {
    int a = *(const int *)pa, b = *(const int *)pb;
    if (distinct_[a] != distinct_[b]) return distinct_[b] - distinct_[a];
    long long l = (long long)total[a] * distinct_[b];
    long long r = (long long)total[b] * distinct_[a];
    if (l != r) return (l > r) - (l < r);
    return (a > b) - (a < b);
}

int main(void) {
    n = (int)readInt();
    if (n <= 0) return 0;
    for (int i = 0; i < n; ++i) {
        readWord(name[i], 16);
        int k = (int)readInt();
        total[i] = k;
        for (int j = 0; j < k; ++j) tag[j] = (int)readInt();
        qsort(tag, k, sizeof(int), cmpInt);
        int d = 0;
        for (int j = 0; j < k; ++j)
            if (j == 0 || tag[j] != tag[j - 1]) ++d;
        distinct_[i] = d;
        ord[i] = i;
    }
    qsort(ord, n, sizeof(int), cmpId);
    for (int i = 0; i < 3; ++i) {
        if (i) putchar(' ');
        if (i < n) fputs(name[ord[i]], stdout);
        else fputs("-", stdout);
    }
    putchar('\n');
    return 0;
}
