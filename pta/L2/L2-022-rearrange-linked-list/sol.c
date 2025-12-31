#include <stdio.h>
#include <stdlib.h>

#define MAX_ADDR 100000

static int data[MAX_ADDR], nxt[MAX_ADDR];
static int order[MAX_ADDR], reordered[MAX_ADDR];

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
    int head = (int)readInt();
    int N = (int)readInt();
    for (int i = 0; i < MAX_ADDR; ++i) nxt[i] = -1;
    for (int i = 0; i < N; ++i) {
        int addr = (int)readInt();
        int val = (int)readInt();
        int na = (int)readInt();
        data[addr] = val;
        nxt[addr] = na;
    }
    int M = 0, cur = head;
    while (cur != -1 && M < MAX_ADDR) {
        order[M++] = cur;
        cur = nxt[cur];
    }
    for (int i = 0; i < M; ++i) {
        if (i % 2 == 0) reordered[i] = order[M - 1 - i / 2];
        else reordered[i] = order[i / 2];
    }
    for (int i = 0; i < M; ++i) {
        int addr = reordered[i];
        int na = (i + 1 < M) ? reordered[i + 1] : -1;
        if (na == -1) printf("%05d %d -1\n", addr, data[addr]);
        else printf("%05d %d %05d\n", addr, data[addr], na);
    }
    return 0;
}
