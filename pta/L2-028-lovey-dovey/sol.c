#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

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
    int M = (int)readInt();
    if (N <= 0) return 0;

    char *female = (char *)calloc((size_t)N, 1);
    int *off = (int *)malloc(sizeof(int) * ((size_t)M + 1));
    int cap = 1024, cnt = 0;
    int *flat = (int *)malloc(sizeof(int) * (size_t)cap);
    char buf[32];

    for (int i = 0; i < M; ++i) {
        off[i] = cnt;
        int K = (int)readInt();
        if (cnt + K > cap) {
            while (cnt + K > cap) cap *= 2;
            flat = (int *)realloc(flat, sizeof(int) * (size_t)cap);
        }
        for (int j = 0; j < K; ++j) {
            readWord(buf, 32);
            int neg = (buf[0] == '-');
            int id = atoi(buf + neg);
            female[id] = (char)neg;
            flat[cnt++] = id;
        }
    }
    off[M] = cnt;

    char sa[32], sb[32];
    readWord(sa, 32);
    readWord(sb, 32);
    int A = atoi(sa + (sa[0] == '-'));
    int B = atoi(sb + (sb[0] == '-'));
    female[A] = (char)(sa[0] == '-');
    female[B] = (char)(sb[0] == '-');

    double *scoreA = (double *)calloc((size_t)N, sizeof(double));
    double *scoreB = (double *)calloc((size_t)N, sizeof(double));

    for (int i = 0; i < M; ++i) {
        int K = off[i + 1] - off[i];
        double add = 1.0 / K;
        int hasA = 0, hasB = 0;
        for (int t = off[i]; t < off[i + 1]; ++t) {
            if (flat[t] == A) hasA = 1;
            if (flat[t] == B) hasB = 1;
        }
        if (hasA) {
            for (int t = off[i]; t < off[i + 1]; ++t) {
                int p = flat[t];
                if (female[p] != female[A]) scoreA[p] += add;
            }
        }
        if (hasB) {
            for (int t = off[i]; t < off[i + 1]; ++t) {
                int p = flat[t];
                if (female[p] != female[B]) scoreB[p] += add;
            }
        }
    }

    const double EPS = 1e-9;
    double maxA = -1.0, maxB = -1.0;
    for (int i = 0; i < N; ++i) {
        if (female[i] != female[A] && scoreA[i] > maxA) maxA = scoreA[i];
        if (female[i] != female[B] && scoreB[i] > maxB) maxB = scoreB[i];
    }

    char mutual = (fabs(scoreA[B] - maxA) <= EPS) && (fabs(scoreB[A] - maxB) <= EPS);
    if (mutual) {
        printf("%s%d %s%d\n", female[A] ? "-" : "", A, female[B] ? "-" : "", B);
    } else {
        for (int i = 0; i < N; ++i)
            if (female[i] != female[A] && fabs(scoreA[i] - maxA) <= EPS)
                printf("%s%d %s%d\n", female[A] ? "-" : "", A, female[i] ? "-" : "", i);
        for (int i = 0; i < N; ++i)
            if (female[i] != female[B] && fabs(scoreB[i] - maxB) <= EPS)
                printf("%s%d %s%d\n", female[B] ? "-" : "", B, female[i] ? "-" : "", i);
    }
    free(female); free(off); free(flat); free(scoreA); free(scoreB);
    return 0;
}
