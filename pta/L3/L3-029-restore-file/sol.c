#include <stdio.h>
#include <stdlib.h>

typedef long long ll;
static const ll MOD1 = 1000000007LL;
static const ll MOD2 = 1000000009LL;
static const ll BASE = 131;

static int n, m;
static int *H;
static int *sval;      /* 所有纸条拼在一起的角点高度 */
static int *sstart;    /* 每张纸条在 sval 中的起点 */
static int *slen;
static ll *sh1, *sh2;
static ll *pw1, *pw2, *pre1, *pre2;
static char *used;
static int *ans;
static int anscnt;

static int dfs(int pos, int cnt) {
    if (pos == n - 1) return cnt == m;
    for (int j = 0; j < m; ++j) {
        if (used[j]) continue;
        int k = slen[j];
        if (pos + k > n) continue;
        ll h1 = ((pre1[pos + k] - pre1[pos] * pw1[k]) % MOD1 + MOD1) % MOD1;
        if (h1 != sh1[j]) continue;
        ll h2 = ((pre2[pos + k] - pre2[pos] * pw2[k]) % MOD2 + MOD2) % MOD2;
        if (h2 != sh2[j]) continue;
        int ok = 1;
        const int *sp = sval + sstart[j];
        for (int i = 0; i < k; ++i)
            if (H[pos + i] != sp[i]) { ok = 0; break; }
        if (!ok) continue;

        used[j] = 1;
        ans[anscnt++] = j + 1;
        if (dfs(pos + k - 1, cnt + 1)) return 1;
        anscnt--;
        used[j] = 0;
    }
    return 0;
}

int main(void) {
    if (scanf("%d", &n) != 1) return 0;
    H = (int *)malloc(sizeof(int) * (size_t)n);
    for (int i = 0; i < n; ++i) scanf("%d", &H[i]);

    if (scanf("%d", &m) != 1) return 0;
    sstart = (int *)malloc(sizeof(int) * (size_t)m);
    slen = (int *)malloc(sizeof(int) * (size_t)m);
    int total = 0, cap2 = 1024;
    sval = (int *)malloc(sizeof(int) * (size_t)cap2);
    for (int i = 0; i < m; ++i) {
        int k;
        scanf("%d", &k);
        sstart[i] = total;
        slen[i] = k;
        while (total + k > cap2) {
            cap2 <<= 1;
            sval = (int *)realloc(sval, sizeof(int) * (size_t)cap2);
        }
        for (int j = 0; j < k; ++j) scanf("%d", &sval[total + j]);
        total += k;
    }

    pw1 = (ll *)malloc(sizeof(ll) * (size_t)(n + 1));
    pw2 = (ll *)malloc(sizeof(ll) * (size_t)(n + 1));
    pre1 = (ll *)malloc(sizeof(ll) * (size_t)(n + 1));
    pre2 = (ll *)malloc(sizeof(ll) * (size_t)(n + 1));
    pw1[0] = pw2[0] = 1;
    for (int i = 1; i <= n; ++i) {
        pw1[i] = pw1[i - 1] * BASE % MOD1;
        pw2[i] = pw2[i - 1] * BASE % MOD2;
    }
    pre1[0] = pre2[0] = 0;
    for (int i = 0; i < n; ++i) {
        pre1[i + 1] = (pre1[i] * BASE + H[i]) % MOD1;
        pre2[i + 1] = (pre2[i] * BASE + H[i]) % MOD2;
    }

    sh1 = (ll *)malloc(sizeof(ll) * (size_t)m);
    sh2 = (ll *)malloc(sizeof(ll) * (size_t)m);
    for (int j = 0; j < m; ++j) {
        ll h1 = 0, h2 = 0;
        for (int i = 0; i < slen[j]; ++i) {
            int v = sval[sstart[j] + i];
            h1 = (h1 * BASE + v) % MOD1;
            h2 = (h2 * BASE + v) % MOD2;
        }
        sh1[j] = h1;
        sh2[j] = h2;
    }

    used = (char *)calloc((size_t)m, 1);
    ans = (int *)malloc(sizeof(int) * (size_t)m);
    anscnt = 0;

    dfs(0, 0);

    for (int i = 0; i < anscnt; ++i) {
        if (i) printf(" ");
        printf("%d", ans[i]);
    }
    printf("\n");
    return 0;
}
