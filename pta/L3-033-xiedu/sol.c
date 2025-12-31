#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned long long ull;

#define MOD 998244353
#define MAXV 50
#define BIG 1000

static int n, K, a[64];
static long long Cmb[64][64];
static int CmbT[64][64];
static ull BIT[64];
static int firstGE[64];
static int remStart;

/* ---------- 一层 DP：掩码分组 + 稀疏 num ---------- */
typedef struct {
    int S, cnt, cap;
    ull *masks, *nz;
    int *ways;
    int hcap, hmask, stamp;
    ull *hkeys;
    int *hvals, *hvis;
} Layer;

static inline int hsh(ull k)
{
    return (int)((k * 0x9E3779B97F4A7C15ull) >> 40);
}

static void layer_rehash(Layer *L)
{
    int nc = L->hcap << 1;
    ull *nk = (ull *)calloc((size_t)nc, sizeof(ull));
    int *nv = (int *)calloc((size_t)nc, sizeof(int));
    int *nvi = (int *)calloc((size_t)nc, sizeof(int));
    L->hkeys = nk; L->hvals = nv; L->hvis = nvi;
    L->hcap = nc; L->hmask = nc - 1; L->stamp = 1;
    for (int i = 0; i < L->cnt; i++) {
        ull k = L->masks[i];
        int h = hsh(k) & L->hmask;
        while (L->hvis[h] == L->stamp) h = (h + 1) & L->hmask;
        L->hvis[h] = L->stamp;
        L->hkeys[h] = k;
        L->hvals[h] = i;
    }
}

static void layer_init(Layer *L, int S, int gcap)
{
    L->S = S; L->cnt = 0; L->cap = gcap;
    L->masks = (ull *)malloc(sizeof(ull) * (size_t)gcap);
    L->nz = (ull *)malloc(sizeof(ull) * (size_t)gcap);
    L->ways = (int *)malloc(sizeof(int) * (size_t)gcap * (size_t)S);
    L->hcap = 8192; L->hmask = L->hcap - 1; L->stamp = 1;
    L->hkeys = (ull *)calloc((size_t)L->hcap, sizeof(ull));
    L->hvals = (int *)calloc((size_t)L->hcap, sizeof(int));
    L->hvis = (int *)calloc((size_t)L->hcap, sizeof(int));
}

static inline void layer_clear(Layer *L)
{
    L->cnt = 0;
    L->stamp++;
}

static inline int layer_find(Layer *L, ull k)
{
    int h = hsh(k) & L->hmask;
    while (L->hvis[h] == L->stamp) {
        if (L->hkeys[h] == k) return L->hvals[h];
        h = (h + 1) & L->hmask;
    }
    return -1;
}

static int layer_create(Layer *L, ull m)
{
    if (L->cnt == L->cap) {
        L->cap <<= 1;
        L->masks = (ull *)realloc(L->masks, sizeof(ull) * (size_t)L->cap);
        L->nz = (ull *)realloc(L->nz, sizeof(ull) * (size_t)L->cap);
        L->ways = (int *)realloc(L->ways, sizeof(int) * (size_t)L->cap * (size_t)L->S);
    }
    int id = L->cnt++;
    L->masks[id] = m;
    L->nz[id] = 0;
    memset(L->ways + (size_t)id * (size_t)L->S, 0, sizeof(int) * (size_t)L->S);
    {
        int h = hsh(m) & L->hmask;
        while (L->hvis[h] == L->stamp) h = (h + 1) & L->hmask;
        L->hvis[h] = L->stamp;
        L->hkeys[h] = m;
        L->hvals[h] = id;
    }
    if ((L->cnt) * 10 >= L->hcap * 7) layer_rehash(L);
    return id;
}

/* 剩余敌人补齐 mask 全部空洞的最小代价；不可达返回 BIG */
static inline int minCost(ull mask)
{
    if (!mask) return 0;
    int pc = __builtin_popcountll(mask);
    int mx = 64 - __builtin_clzll(mask);
    if (mx - pc > n - remStart) return BIG;
    long long cost = 0;
    int ptr = remStart;
    for (;;) {
        ull lb = (mask + 1) & ~mask;
        int v = __builtin_ctzll(lb) + 1;
        if (v > MAXV) break;
        int j = firstGE[v];
        if (j < ptr) j = ptr;
        if (j >= n) break;
        cost += a[j] - v;
        if (cost > K) return BIG;
        mask |= lb;
        ptr = j + 1;
    }
    int v = __builtin_ctzll((mask + 1) & ~mask) + 1;
    return (v <= mx) ? BIG : (int)cost;
}

static long long pw(long long b, long long e)
{
    long long r = 1;
    b %= MOD;
    while (e) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

static int cmp_int(const void *x, const void *y)
{
    int p = *(const int *)x, q = *(const int *)y;
    return p < q ? -1 : (p > q ? 1 : 0);
}

int main(void)
{
    if (scanf("%d %d", &n, &K) != 2) return 0;
    for (int i = 0; i < n; ++i) scanf("%d", &a[i]);
    qsort(a, (size_t)n, sizeof(int), cmp_int);

    for (int i = 0; i <= K; ++i) {
        Cmb[i][0] = 1;
        for (int j = 1; j <= i; ++j)
            Cmb[i][j] = (Cmb[i - 1][j - 1] + Cmb[i - 1][j]) % MOD;
    }
    for (int c = 0; c <= K; ++c)
        for (int num = c; num <= K; ++num) CmbT[c][num] = (int)Cmb[num][c];
    for (int b = 1; b <= MAXV; ++b) BIT[b] = 1ull << (b - 1);

    long long totalMax = 0;
    for (int i = 0; i < n; ++i) totalMax += a[i] - 1;
    if (K > totalMax) { printf("0\n"); return 0; }

    const int S = K + 1;
    static Layer cur, nxt;
    layer_init(&cur, S, 4096);
    layer_init(&nxt, S, 4096);
    int id0 = layer_create(&cur, 0);
    cur.nz[id0] = 1ull << K;
    cur.ways[id0 * S + K] = 1;

    long long ans = 0;
    for (int i = 0; i < n; ++i) {
        const int ai = a[i];

        if (i == n - 1) {
            for (int id = 0; id < cur.cnt; ++id) {
                ull mask = cur.masks[id], bits = cur.nz[id];
                if (!bits) continue;
                const int *wrow = &cur.ways[(size_t)id * S];
                for (int b = ai; b >= 1; --b) {
                    ull nm = mask | BIT[b];
                    if (nm & (nm + 1)) continue;
                    int c = ai - b;
                    if (c > K || !((bits >> c) & 1)) continue;
                    ans += wrow[c];
                    if (ans >= MOD) ans -= MOD;
                }
            }
            break;
        }

        layer_clear(&nxt);
        remStart = i + 1;
        {
            int p = n;
            for (int v = MAXV; v >= 1; --v) {
                while (p > remStart && a[p - 1] >= v) --p;
                firstGE[v] = p;
            }
        }

        for (int id = 0; id < cur.cnt; ++id) {
            ull mask = cur.masks[id], bits = cur.nz[id];
            if (!bits) continue;
            const int *wrow = &cur.ways[(size_t)id * S];
            int maxNum = 63 - __builtin_clzll(bits);
            int reqSelf = (mask & ((1ull << ai) - 1)) ? minCost(mask) : 0;

            for (int b = ai; b >= 1; --b) {
                int c = ai - b;
                if (c > maxNum) break;
                ull nm = mask | BIT[b];
                int req = (nm == mask) ? reqSelf : minCost(nm);
                int need = c + req;
                if (need > maxNum) continue;
                ull take = bits & (~0ull << need);
                if (!take) continue;

                int nid = layer_find(&nxt, nm);
                if (nid < 0) nid = layer_create(&nxt, nm);
                int *trow = &nxt.ways[(size_t)nid * S];
                ull t = take;
                while (t) {
                    int num = __builtin_ctzll(t);
                    t &= t - 1;
                    int nn = num - c;
                    trow[nn] = (int)((trow[nn] + 1LL * wrow[num] * CmbT[c][num]) % MOD);
                }
                nxt.nz[nid] |= (take >> c);
            }
        }
        Layer tmp = cur; cur = nxt; nxt = tmp;
    }

    long long den = 1;
    for (int i = 0; i < K; ++i) den = den * n % MOD;
    printf("%lld\n", ans % MOD * pw(den, MOD - 2) % MOD);
    return 0;
}
