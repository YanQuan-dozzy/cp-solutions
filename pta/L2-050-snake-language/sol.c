#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXN 100005
#define MAXL 64

static char line[MAXN][MAXL];
static char sig[MAXN][MAXL];
static int order[MAXN];

/* 取每个词的首字母（跳过连续空格） */
static void make_sig(const char *s, char *out) {
    int k = 0;
    const char *p = s;
    while (*p) {
        while (*p == ' ') ++p;
        if (!*p) break;
        out[k++] = *p;
        while (*p && *p != ' ') ++p;
    }
    out[k] = '\0';
}

static int cmpidx(const void *pa, const void *pb) {
    int ia = *(const int *)pa;
    int ib = *(const int *)pb;
    int c = strcmp(sig[ia], sig[ib]);
    if (c) return c;
    return strcmp(line[ia], line[ib]);
}

static void read_line(char *buf, int size) {
    if (!fgets(buf, size, stdin)) {
        buf[0] = '\0';
        return;
    }
    size_t l = strlen(buf);
    while (l && (buf[l - 1] == '\n' || buf[l - 1] == '\r')) buf[--l] = '\0';
}

int main(void) {
    char buf[MAXL];
    read_line(buf, MAXL);
    int n = atoi(buf);
    if (n < 0) n = 0;

    for (int i = 0; i < n; ++i) {
        read_line(line[i], MAXL);
        make_sig(line[i], sig[i]);
    }

    for (int i = 0; i < n; ++i) order[i] = i;
    /* 先按签名、再按整句排序：同签名的句子自然排在一起且已按字典序 */
    qsort(order, (size_t)n, sizeof(int), cmpidx);

    read_line(buf, MAXL);
    int m = atoi(buf);

    for (int t = 0; t < m; ++t) {
        read_line(buf, MAXL);
        char qs[MAXL];
        make_sig(buf, qs);

        int lo = 0, hi = n;
        while (lo < hi) {
            int mid = (lo + hi) >> 1;
            if (strcmp(sig[order[mid]], qs) < 0) lo = mid + 1;
            else hi = mid;
        }

        if (lo < n && strcmp(sig[order[lo]], qs) == 0) {
            int first = 1;
            for (int k = lo; k < n && strcmp(sig[order[k]], qs) == 0; ++k) {
                if (!first) putchar('|');
                fputs(line[order[k]], stdout);
                first = 0;
            }
            putchar('\n');
        } else {
            fputs(buf, stdout);
            putchar('\n');
        }
    }
    return 0;
}
