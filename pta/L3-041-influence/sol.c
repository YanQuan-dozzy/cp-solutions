#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* L3-041 影响力 —— 切比雪夫距离和 O(1) 公式，逐格 O(nm) */

typedef long long ll;

static char ibuf[1 << 20];
static int ilen = 0, ipos = 0;

static inline int gc(void)
{
    if (ipos >= ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}

static inline ll readInt(void)
{
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    int neg = 0;
    if (c == '-') { neg = 1; c = gc(); }
    ll x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return neg ? -x : x;
}

static inline ll ssq(ll t) { return t * (t + 1) * (2 * t + 1) / 6; }
static inline ll s1(ll a, ll b) { return (a + b) * (b - a + 1) / 2; }

static ll P(ll u, ll v, ll T)
{
    if (u > v) { ll t = u; u = v; v = t; }
    ll res = ssq(u);
    res += u * s1(u + 1, v);
    res += u * v * (T - v);
    return res;
}

static inline ll M(ll x, ll T) { return x * (x + 1) / 2 + x * (T - x); }

int main(void)
{
    ll n = readInt(), m = readInt();
    ll nm = n * m;
    ll *s = (ll *)malloc((size_t)nm * sizeof(ll));
    if (!s) return 0;
    for (ll k = 0; k < nm; ++k) s[(size_t)k] = readInt();

    size_t cap = (size_t)nm * 21 + 16, len = 0;
    char *out = (char *)malloc(cap);

    char tmp[24];
    for (ll i = 0; i < n; ++i) {
        ll L = i, R = n - 1 - i;
        for (ll j = 0; j < m; ++j) {
            ll Lc = j, Rc = m - 1 - j;
            ll T = L;
            if (R > T) T = R;
            if (Lc > T) T = Lc;
            if (Rc > T) T = Rc;
            ll Nt = T + 1;

            ll sumfg = Nt
                     + M(L, T) + M(R, T) + M(Lc, T) + M(Rc, T)
                     + P(L, Lc, T) + P(L, Rc, T) + P(R, Lc, T) + P(R, Rc, T);

            ll distSum = Nt * nm - sumfg;
            ll ans = s[(size_t)(i * m + j)] * distSum;

            int p = 0;
            if (ans == 0) tmp[p++] = '0';
            else {
                ll x = ans;
                if (x < 0) { out[len++] = '-'; x = -x; }
                while (x) { tmp[p++] = (char)('0' + x % 10); x /= 10; }
            }
            while (p) out[len++] = tmp[--p];
            out[len++] = (j + 1 == m) ? '\n' : ' ';
        }
    }
    fwrite(out, 1, len, stdout);
    return 0;
}
