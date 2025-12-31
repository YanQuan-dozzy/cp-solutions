#include <stdio.h>
#include <stdlib.h>

#define MAX_ID 10000

static int parent_[MAX_ID + 1];
static char present_[MAX_ID + 1];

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

static int find(int x) {
    int r = x;
    while (parent_[r] != r) r = parent_[r];
    while (parent_[x] != r) { int t = parent_[x]; parent_[x] = r; x = t; }
    return r;
}

static void unite(int a, int b) {
    a = find(a); b = find(b);
    if (a != b) parent_[a] = b;
}

int main(void) {
    for (int i = 0; i <= MAX_ID; ++i) parent_[i] = i;

    int N = (int)readInt();
    for (int i = 0; i < N; ++i) {
        int K = (int)readInt();
        int first = -1;
        for (int j = 0; j < K; ++j) {
            int p = (int)readInt();
            present_[p] = 1;
            if (j == 0) first = p;
            else unite(first, p);
        }
    }

    int totalPeople = 0, tribes = 0;
    for (int i = 1; i <= MAX_ID; ++i) {
        if (!present_[i]) continue;
        ++totalPeople;
        if (find(i) == i) ++tribes;
    }
    printf("%d %d\n", totalPeople, tribes);

    int Q = (int)readInt();
    while (Q-- > 0) {
        int a = (int)readInt(), b = (int)readInt();
        puts(find(a) == find(b) ? "Y" : "N");
    }
    return 0;
}
