#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LOG 18
#define MAXN 100000

static int n;
static char (*given)[24];
static char (*sur)[24];
static int *par, *dep, *gender;
static int up[LOG][MAXN + 1];
static int *ht;
static int htcap;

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

static unsigned long long hashStr(const char *s) {
    unsigned long long h = 1469598103934665603ULL;
    while (*s) {
        h ^= (unsigned char)*s++;
        h *= 1099511628211ULL;
    }
    return h;
}

static void htPut(int id) {
    unsigned long long h = hashStr(given[id]);
    int i = (int)(h & (unsigned long long)(htcap - 1));
    while (ht[i]) i = (i + 1) & (htcap - 1);
    ht[i] = id;
}

static int htGet(const char *key) {
    unsigned long long h = hashStr(key);
    int i = (int)(h & (unsigned long long)(htcap - 1));
    while (ht[i]) {
        if (strcmp(given[ht[i]], key) == 0) return ht[i];
        i = (i + 1) & (htcap - 1);
    }
    return 0;
}

static int lift(int x, int d) {
    for (int k = 0; k < LOG; ++k)
        if ((d >> k) & 1) x = up[k][x];
    return x;
}

static int isAncestor(int a, int b) {
    if (a == 0 || b == 0) return 0;
    if (dep[a] > dep[b]) return 0;
    return lift(b, dep[b] - dep[a]) == a;
}

int main(void) {
    n = (int)readInt();
    if (n <= 0) return 0;

    given = (char (*)[24])malloc(sizeof(char[24]) * ((size_t)n + 1));
    sur = (char (*)[24])malloc(sizeof(char[24]) * ((size_t)n + 1));
    par = (int *)calloc((size_t)n + 1, sizeof(int));
    dep = (int *)malloc(sizeof(int) * ((size_t)n + 1));
    gender = (int *)calloc((size_t)n + 1, sizeof(int));

    htcap = 4;
    while (htcap < 2 * n + 4) htcap <<= 1;
    ht = (int *)calloc((size_t)htcap, sizeof(int));

    for (int i = 1; i <= n; ++i) {
        readWord(given[i], 24);
        readWord(sur[i], 24);
        htPut(i);
    }

    for (int i = 1; i <= n; ++i) {
        int len = (int)strlen(sur[i]);
        if (len >= 4 && strcmp(sur[i] + len - 4, "sson") == 0) gender[i] = 1;
        else if (len >= 7 && strcmp(sur[i] + len - 7, "sdottir") == 0) gender[i] = 0;
        else gender[i] = (sur[i][len - 1] == 'm') ? 1 : 0;
    }

    char fbuf[24];
    for (int i = 1; i <= n; ++i) {
        int len = (int)strlen(sur[i]);
        if (len >= 4 && strcmp(sur[i] + len - 4, "sson") == 0) {
            memcpy(fbuf, sur[i], (size_t)(len - 4));
            fbuf[len - 4] = '\0';
            par[i] = htGet(fbuf);
        } else if (len >= 7 && strcmp(sur[i] + len - 7, "sdottir") == 0) {
            memcpy(fbuf, sur[i], (size_t)(len - 7));
            fbuf[len - 7] = '\0';
            par[i] = htGet(fbuf);
        }
    }

    int *path = (int *)malloc(sizeof(int) * ((size_t)n + 1));
    for (int i = 0; i <= n; ++i) dep[i] = -1;
    for (int i = 1; i <= n; ++i) {
        if (dep[i] >= 0) continue;
        int len = 0, u = i;
        while (u != 0 && dep[u] < 0) { path[len++] = u; u = par[u]; }
        int d = (u == 0) ? -1 : dep[u];
        for (int k = len - 1; k >= 0; --k) dep[path[k]] = ++d;
    }

    for (int i = 1; i <= n; ++i) up[0][i] = par[i];
    for (int k = 1; k < LOG; ++k)
        for (int i = 1; i <= n; ++i) up[k][i] = up[k - 1][up[k - 1][i]];

    int m = (int)readInt();
    char g1[24], s1[24], g2[24], s2[24];
    while (m-- > 0) {
        readWord(g1, 24); readWord(s1, 24);
        readWord(g2, 24); readWord(s2, 24);
        int i1 = htGet(g1), i2 = htGet(g2);
        if (!i1 || !i2) { puts("NA"); continue; }
        if (gender[i1] == gender[i2]) { puts("Whatever"); continue; }
        int no = 0, x = i1;
        for (int d = 0; d <= 3 && x != 0; ++d) {
            if (isAncestor(x, i2)) { no = 1; break; }
            x = par[x];
        }
        if (!no) {
            int y = i2;
            for (int d = 0; d <= 3 && y != 0; ++d) {
                if (isAncestor(y, i1)) { no = 1; break; }
                y = par[y];
            }
        }
        puts(no ? "No" : "Yes");
    }
    return 0;
}
