#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 后缀数组（倍增 + 计数排序）+ Kasai LCP，O(L log L)，L ≤ 1048576 */

#define MAXL 1100005

static int sa[MAXL], rk[MAXL], tmp_[MAXL], c_[MAXL];
static int lcp_[MAXL], pos_[MAXL];
static unsigned char s[MAXL];
static int L;

static void build_sa(void) {
    int n = L + 1;                 /* 含哨兵 '\0'（值为 0，比所有可打印字符小） */
    int ALPHA = 257;
    int m = ALPHA > n ? ALPHA : n;
    memset(c_, 0, sizeof(int) * m);
    for (int i = 0; i < n; ++i) ++c_[s[i]];
    for (int i = 1; i < ALPHA; ++i) c_[i] += c_[i - 1];
    for (int i = n - 1; i >= 0; --i) sa[--c_[s[i]]] = i;

    rk[sa[0]] = 0;
    int classes = 1;
    for (int i = 1; i < n; ++i) {
        if (s[sa[i]] != s[sa[i - 1]]) ++classes;
        rk[sa[i]] = classes - 1;
    }

    static int pn[MAXL], cn[MAXL];
    for (int h = 0; (1 << h) < n; ++h) {
        int len = 1 << h;
        for (int i = 0; i < n; ++i) {
            pn[i] = sa[i] - len;
            if (pn[i] < 0) pn[i] += n;
        }
        memset(c_, 0, sizeof(int) * classes);
        for (int i = 0; i < n; ++i) ++c_[rk[pn[i]]];
        for (int i = 1; i < classes; ++i) c_[i] += c_[i - 1];
        for (int i = n - 1; i >= 0; --i) sa[--c_[rk[pn[i]]]] = pn[i];

        cn[sa[0]] = 0;
        int nc = 1;
        for (int i = 1; i < n; ++i) {
            int cur = sa[i], prv = sa[i - 1];
            int cur2 = cur + len; if (cur2 >= n) cur2 -= n;
            int prv2 = prv + len; if (prv2 >= n) prv2 -= n;
            if (rk[cur] != rk[prv] || rk[cur2] != rk[prv2]) ++nc;
            cn[cur] = nc - 1;
        }
        memcpy(rk, cn, sizeof(int) * n);
        classes = nc;
        if (classes == n) break;
    }
    /* 去掉哨兵后缀（sa[0] = 哨兵位置 = L） */
    for (int i = 1; i <= L; ++i) sa[i - 1] = sa[i];
}

int main(void) {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    getchar();                     /* 吃掉行尾换行 */
    int ch;
    L = 0;
    while ((ch = getchar()) != EOF && ch != '\n') s[L++] = (unsigned char)ch;
    if (L > 0 && s[L - 1] == '\r') --L;
    s[L] = 0;                      /* 哨兵 */

    build_sa();

    /* Kasai */
    for (int i = 0; i < L; ++i) pos_[sa[i]] = i;
    int h = 0;
    for (int i = 0; i < L; ++i) {
        int r = pos_[i];
        if (r == 0) { h = 0; continue; }
        int j = sa[r - 1];
        while (i + h < L && j + h < L && s[i + h] == s[j + h]) ++h;
        lcp_[r] = h;
        if (h) --h;
    }

    int bestCnt = -1, bestPos = -1;
    int i = 0;
    while (i < L) {
        int j = i + 1;
        while (j < L && lcp_[j] >= N) ++j;
        int cnt = j - i;
        if (sa[i] + N <= L && cnt > bestCnt) {
            bestCnt = cnt;
            bestPos = sa[i];
        }
        i = j;
    }

    fwrite(s + bestPos, 1, N, stdout);
    printf(" %d\n", bestCnt);
    return 0;
}
