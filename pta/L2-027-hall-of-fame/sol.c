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

static int n, g, k;
static char (*id)[20];
static int *score;
static int *ord;

/* 分数降序；同分按账号字典序升序 */
static int cmpId(const void *pa, const void *pb) {
    int a = *(const int *)pa, b = *(const int *)pb;
    if (score[a] != score[b]) return score[b] - score[a];
    return strcmp(id[a], id[b]);
}

int main(void) {
    n = (int)readInt();
    g = (int)readInt();
    k = (int)readInt();
    if (n <= 0) return 0;

    id = (char (*)[20])malloc(sizeof(char[20]) * (size_t)n);
    score = (int *)malloc(sizeof(int) * (size_t)n);
    ord = (int *)malloc(sizeof(int) * (size_t)n);

    long long voucher = 0;
    for (int i = 0; i < n; ++i) {
        readWord(id[i], 20);
        score[i] = (int)readInt();
        if (score[i] >= g) voucher += 50;
        else if (score[i] >= 60) voucher += 20;
        ord[i] = i;
    }
    printf("%lld\n", voucher);

    qsort(ord, n, sizeof(int), cmpId);
    int rank = 0;
    for (int i = 0; i < n; ++i) {
        if (i == 0 || score[ord[i]] != score[ord[i - 1]]) rank = i + 1;
        if (rank > k) break;
        printf("%d %s %d\n", rank, id[ord[i]], score[ord[i]]);
    }
    free(id); free(score); free(ord);
    return 0;
}
