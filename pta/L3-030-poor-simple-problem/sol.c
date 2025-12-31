/* L3-030 可怜的简单题 —— 莫比乌斯反演 + 杜教筛，C11 版（与 sol.cpp 同算法） */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <stdint.h>

typedef long long ll;
typedef __int128 i128;

static ll n, p, T, bigCnt;
static int *pref;
static ll *big;
static const ll LIMIT = 22000000LL;

static ll mulmod(ll a, ll b) { return (ll)((i128)a * b % p); }

static ll powmod(ll a, ll e) {
    a %= p;
    ll r = 1 % p;
    while (e) {
        if (e & 1) r = mulmod(r, a);
        a = mulmod(a, a);
        e >>= 1;
    }
    return r;
}

static ll getM(ll x) {
    if (x <= T) return pref[(int)x];
    return big[(int)(n / x)];
}

int main(void) {
    if (scanf("%lld %lld", &n, &p) != 2) return 0;

    T = (ll)powl((long double)n, 2.0L / 3.0L);
    if (T < 1) T = 1;
    if (T > n) T = n;
    if (T > LIMIT) T = LIMIT;

    /* 线性筛 mu */
    int8_t *mu = (int8_t *)malloc((size_t)(T + 1));
    unsigned char *comp = (unsigned char *)calloc((size_t)(T + 1), 1);
    int *primes = (int *)malloc(sizeof(int) * (size_t)(T / 10 + 100));
    int pc = 0;

    mu[0] = 0;
    if (T >= 1) mu[1] = 1;
    for (int i = 2; i <= (int)T; ++i) {
        if (!comp[i]) {
            primes[pc++] = i;
            mu[i] = -1;
        }
        for (int t = 0; t < pc; ++t) {
            ll v = (ll)i * primes[t];
            if (v > T) break;
            comp[(int)v] = 1;
            if (i % primes[t] == 0) {
                mu[(int)v] = 0;
                break;
            }
            mu[(int)v] = (int8_t)(-mu[i]);
        }
    }

    pref = (int *)malloc(sizeof(int) * (size_t)(T + 1));
    pref[0] = 0;
    for (int i = 1; i <= (int)T; ++i) pref[i] = pref[i - 1] + (int)mu[i];
    free(mu);
    free(comp);
    free(primes);

    /* 所有 > T 的查询值都是 n / i 的形式 */
    bigCnt = n / (T + 1);
    big = (ll *)calloc((size_t)(bigCnt + 1), sizeof(ll));

    for (ll i = bigCnt; i >= 1; --i) {
        ll x = n / i;
        ll res = 1;
        for (ll l = 2, r; l <= x; l = r + 1) {
            ll q = x / l;
            r = x / q;
            ll mq = (q <= T ? (ll)pref[(int)q] : big[(int)(n / q)]);
            res -= (r - l + 1) * mq;
        }
        big[(int)i] = res;
    }

    /* 数论分块 */
    ll cap = (ll)(2.0L * sqrtl((long double)n)) + 10;
    ll *qs = (ll *)malloc(sizeof(ll) * (size_t)cap);
    ll *prod = (ll *)malloc(sizeof(ll) * (size_t)cap);
    int G = 0;

    ll cur = 1;
    for (ll l = 2, r; l <= n; l = r + 1) {
        ll q = n / l;
        r = n / q;
        qs[G] = q;
        cur = mulmod(cur, n - q);
        prod[G] = cur;
        G++;
    }

    ll invAll = powmod(cur, p - 2);
    for (int i = G - 1; i >= 0; --i) {
        ll d = n - qs[i];
        ll prefix = (i == 0 ? 1 : prod[i - 1]);
        ll inv = mulmod(invAll, prefix);
        invAll = mulmod(invAll, d);
        prod[i] = inv;
    }

    ll sum = 0;
    ll lastM = 1;
    for (int i = 0; i < G; ++i) {
        ll q = qs[i];
        ll r = n / q;
        ll curM = getM(r);
        ll coeff = (curM - lastM) % p;
        if (coeff < 0) coeff += p;
        lastM = curM;
        ll term = mulmod(q, prod[i]);
        term = mulmod(term, coeff);
        sum += term;
        if (sum >= p) sum -= p;
    }

    ll ans = (1 - sum) % p;
    if (ans < 0) ans += p;
    printf("%lld\n", ans);
    return 0;
}
