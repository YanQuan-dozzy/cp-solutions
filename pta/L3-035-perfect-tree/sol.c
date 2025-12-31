#include <stdio.h>
#include <stdlib.h>

/* 完美树 —— 树形 DP + 期望 O(N) 选择（手写 quickselect 等价 nth_element） */

#define MAXN 100005

static const long long INF = (long long)4e18;

static char ibuf[1 << 23];
static int head[MAXN], kcnt[MAXN];
static int col_[MAXN], pcost[MAXN];
static int flat[MAXN];
static int sz[MAXN];
static long long dlt[MAXN];
static long long dp0[MAXN], dp1[MAXN];
static int order_[MAXN], stk[MAXN];

static char *pIn;

static int nextInt(void)
{
    while (*pIn && (*pIn < '0' || *pIn > '9')) ++pIn;
    int x = 0;
    while (*pIn >= '0' && *pIn <= '9') x = x * 10 + (*pIn++ - '0');
    return x;
}

/* 使 a[k] 就位：其左侧都不大于 a[k]，右侧都不小于 a[k] */
static void nthSelect(long long *a, int n, int k)
{
    int lo = 0, hi = n - 1;
    while (lo < hi) {
        long long pivot = a[(lo + hi) >> 1];
        int i = lo, j = hi;
        while (i <= j) {
            while (a[i] < pivot) ++i;
            while (a[j] > pivot) --j;
            if (i <= j) {
                long long t = a[i]; a[i] = a[j]; a[j] = t;
                ++i; --j;
            }
        }
        if (k <= j) hi = j;
        else if (k >= i) lo = i;
        else break;
    }
}

int main(void)
{
    size_t len = 0;
    for (size_t r; len + 1 < sizeof(ibuf) &&
                   (r = fread(ibuf + len, 1, sizeof(ibuf) - 1 - len, stdin)) > 0; )
        len += r;
    ibuf[len] = '\0';
    pIn = ibuf;

    const int N = nextInt();
    if (N <= 0) return 0;

    for (int i = 1, ptr = 0; i <= N; ++i) {
        col_[i] = nextInt();
        pcost[i] = nextInt();
        const int k = nextInt();
        kcnt[i] = k;
        head[i] = ptr;
        for (int j = 0; j < k; ++j) flat[ptr++] = nextInt();
    }

    int top = 0, on = 0;
    order_[on++] = 1;
    stk[top++] = 1;
    while (top) {
        const int u = stk[--top];
        for (int i = head[u], e = head[u] + kcnt[u]; i < e; ++i) {
            const int v = flat[i];
            order_[on++] = v;
            stk[top++] = v;
        }
    }

    for (int idx = on - 1; idx >= 0; --idx) {
        const int u = order_[idx];

        int s = 1, base = 0, odd = 0;
        long long sum0 = 0;
        for (int i = head[u], e = head[u] + kcnt[u]; i < e; ++i) {
            const int v = flat[i];
            s += sz[v];
            base += sz[v] >> 1;
            sum0 += dp0[v];
            if (sz[v] & 1) dlt[odd++] = dp1[v] - dp0[v];
        }
        sz[u] = s;

        const long long need = (s >> 1) - base;
        long long hi = need + 1;
        if (hi > odd) hi = odd;

        long long sHi = INF, sPrev1 = INF, sPrev2 = INF;
        if (hi >= 0) {
            if (hi < odd) nthSelect(dlt, odd, (int)hi);
            long long S = 0, m1 = -(1LL << 62), m2 = -(1LL << 62);
            for (long long i = 0; i < hi; ++i) {
                const long long x = dlt[i];
                S += x;
                if (x > m1) { m2 = m1; m1 = x; } else if (x > m2) m2 = x;
            }
            sHi = S;
            if (hi >= 1) sPrev1 = S - m1;
            if (hi >= 2) sPrev2 = S - m1 - m2;
        }

        const long long cu0 = col_[u] ? pcost[u] : 0;
        const long long cu1 = col_[u] ? 0 : pcost[u];

        long long p_need_m1 = (need - 1 < 0 || need - 1 > odd) ? INF :
                              (need - 1 == hi ? sHi : (need - 1 == hi - 1 ? sPrev1 :
                              (need - 1 == hi - 2 ? sPrev2 : INF)));
        long long p_need = (need < 0 || need > odd) ? INF :
                           (need == hi ? sHi : (need == hi - 1 ? sPrev1 :
                           (need == hi - 2 ? sPrev2 : INF)));
        long long p_need_p1 = (need + 1 < 0 || need + 1 > odd) ? INF :
                              (need + 1 == hi ? sHi : (need + 1 == hi - 1 ? sPrev1 :
                              (need + 1 == hi - 2 ? sPrev2 : INF)));

        long long a1 = p_need_m1 + cu1, a2 = p_need + cu0;
        dp0[u] = sum0 + (a1 < a2 ? a1 : a2);
        if (s & 1) {
            long long b1 = p_need + cu1, b2 = p_need_p1 + cu0;
            dp1[u] = sum0 + (b1 < b2 ? b1 : b2);
        } else {
            dp1[u] = INF;
        }
    }

    printf("%lld\n", dp0[1] < dp1[1] ? dp0[1] : dp1[1]);
    return 0;
}
