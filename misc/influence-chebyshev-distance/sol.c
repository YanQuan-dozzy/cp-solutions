/* 国际关系模型：切比雪夫距离总代价
 * D(i,j) = sum_{t>=0} (n*m - f_i(t)*g_j(t))，其中
 *   f_i(t) = 1 + min(L,t) + min(R,t)，L=i、R=n-1-i；列方向同理。
 * 展开后每项用平方和 / 等差数列闭式求和，单格 O(1)，总 O(n*m)。
 */
#include <stdio.h>
#include <stdlib.h>

static char ibuf[1 << 20];
static int ilen = 0, ipos = 0;

static int gc(void) {
    if (ipos >= ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static long long readInt(void) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    int neg = 0;
    if (c == '-') { neg = 1; c = gc(); }
    long long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return neg ? -x : x;
}

/* sum_{i=0}^{t} i^2 */
static long long ssq(long long t) { return t * (t + 1) * (2 * t + 1) / 6; }

/* sum_{i=a}^{b} i */
static long long s1(long long a, long long b) { return (a + b) * (b - a + 1) / 2; }

/* sum_{t=0}^{T} min(u,t)*min(v,t)，0 <= u,v <= T */
static long long P(long long u, long long v, long long T) {
    if (u > v) { long long t = u; u = v; v = t; }
    long long res = ssq(u);
    res += u * s1(u + 1, v);
    res += u * v * (T - v);
    return res;
}

/* sum_{t=0}^{T} min(x,t)，0 <= x <= T */
static long long M(long long x, long long T) { return x * (x + 1) / 2 + x * (T - x); }

int main(void) {
    long long n = readInt(), m = readInt();
    if (n <= 0 || m <= 0) return 0;
    long long nm = n * m;

    long long *s = (long long *)malloc(sizeof(long long) * (size_t)nm);
    char *out = (char *)malloc((size_t)nm * 21 + 16);
    if (!s || !out) return 0;
    for (long long k = 0; k < nm; ++k) s[k] = readInt();

    size_t olen = 0;
    char tmp[24];

    for (long long i = 0; i < n; ++i) {
        long long L = i, R = n - 1 - i;
        for (long long j = 0; j < m; ++j) {
            long long Lc = j, Rc = m - 1 - j;
            long long T = L > R ? L : R;
            if (Lc > T) T = Lc;
            if (Rc > T) T = Rc;
            long long Nt = T + 1;

            long long sumfg = Nt
                + M(L, T) + M(R, T) + M(Lc, T) + M(Rc, T)
                + P(L, Lc, T) + P(L, Rc, T) + P(R, Lc, T) + P(R, Rc, T);

            long long distSum = Nt * nm - sumfg;
            long long ans = s[i * m + j] * distSum;

            int p = 0;
            if (ans == 0) {
                tmp[p++] = '0';
            } else {
                long long x = ans;
                while (x) { tmp[p++] = (char)('0' + x % 10); x /= 10; }
            }
            while (p) out[olen++] = tmp[--p];
            out[olen++] = (j + 1 == m) ? '\n' : ' ';
        }
    }
    fwrite(out, 1, olen, stdout);

    free(s);
    free(out);
    return 0;
}
