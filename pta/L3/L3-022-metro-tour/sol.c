#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAXN 205
#define INF 1000000000
#define NW ((MAXN + 63) / 64)

static int dist_[MAXN][MAXN];
static int is_end[MAXN];
static unsigned long long reach_[MAXN][NW];

static int read_nonblank(char *buf, int cap) {
    while (fgets(buf, cap, stdin)) {
        char *q = buf;
        while (*q && isspace((unsigned char)*q)) ++q;
        if (*q) return 1;
    }
    return 0;
}

/* 读一个十进制整数；跳过非数字字符 */
static int next_int(const char *s, int *p) {
    while (s[*p] && !isdigit((unsigned char)s[*p])) ++(*p);
    int x = 0;
    while (s[*p] && isdigit((unsigned char)s[*p])) {
        x = x * 10 + (s[*p] - '0');
        ++(*p);
    }
    return x;
}

static void bit_set(int i, int v) { reach_[i][v >> 6] |= 1ULL << (v & 63); }
static int bit_test(int i, int v) { return (reach_[i][v >> 6] >> (v & 63)) & 1ULL; }

int main(void) {
    int N, M, K;
    if (scanf("%d %d %d", &N, &M, &K) != 3) return 0;

    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) dist_[i][j] = INF;
        dist_[i][i] = 0;
    }

    char line[65536];
    for (int i = 0; i < M; ++i) {
        if (!read_nonblank(line, sizeof line)) break;

        int p = 0;
        int first = next_int(line, &p) - 1;
        int prev = first, last = first;

        for (;;) {
            while (line[p] && !isdigit((unsigned char)line[p])) ++p;
            if (!line[p]) break;
            int w = next_int(line, &p);
            int cur = next_int(line, &p) - 1;
            if (w < dist_[prev][cur]) {
                dist_[prev][cur] = w;
                dist_[cur][prev] = w;
            }
            prev = cur;
            last = cur;
        }
        is_end[first] = 1;
        is_end[last] = 1;
    }

    /* Floyd */
    for (int k = 0; k < N; ++k) {
        const int *dk = dist_[k];
        for (int i = 0; i < N; ++i) {
            int dik = dist_[i][k];
            if (dik == INF) continue;
            int *di = dist_[i];
            for (int j = 0; j < N; ++j) {
                int nd = dik + dk[j];
                if (nd < di[j]) di[j] = nd;
            }
        }
    }

    /* 每个站点能下车的集合 */
    static int ord[MAXN];
    for (int u = 0; u < N; ++u) {
        int cnt = 0;
        for (int v = 0; v < N; ++v)
            if (dist_[u][v] != INF) ord[cnt++] = v;

        /* 按 dist_[u][v] 升序插入排序（N <= 200） */
        for (int i = 1; i < cnt; ++i) {
            int t = ord[i], j = i - 1;
            while (j >= 0 && dist_[u][ord[j]] > dist_[u][t]) {
                ord[j + 1] = ord[j];
                --j;
            }
            ord[j + 1] = t;
        }

        bit_set(u, u);   /* 起点本身也能拍照 */

        for (int l = 0; l < cnt; ) {
            int r = l;
            int fare = 2 + dist_[u][ord[l]] / K;
            while (r < cnt && 2 + dist_[u][ord[r]] / K == fare) ++r;
            int mx = dist_[u][ord[r - 1]];
            for (int t = l; t < r; ++t) {
                int v = ord[t];
                if (dist_[u][v] == mx || is_end[v]) bit_set(u, v);
            }
            l = r;
        }
    }

    /* 传递闭包（按 64 位字合并） */
    for (int k = 0; k < N; ++k) {
        int word = k >> 6;
        unsigned long long mask = 1ULL << (k & 63);
        for (int i = 0; i < N; ++i) {
            if (reach_[i][word] & mask) {
                for (int w = 0; w < NW; ++w) reach_[i][w] |= reach_[k][w];
            }
        }
    }

    int Q;
    if (scanf("%d", &Q) != 1) return 0;
    while (Q-- > 0) {
        int s;
        if (scanf("%d", &s) != 1) break;
        --s;
        int fst = 1;
        for (int v = 0; v < N; ++v) {
            if (!bit_test(s, v)) continue;
            if (!fst) putchar(' ');
            printf("%d", v + 1);
            fst = 0;
        }
        putchar('\n');
    }
    return 0;
}
