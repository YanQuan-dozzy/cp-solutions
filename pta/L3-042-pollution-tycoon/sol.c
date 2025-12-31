#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* L3-042 污染大亨 —— 同构子树压缩 + 按状态缓存天数向量的记忆化 DP */

#define MOD 998244353
#define MAXN 45

static int n;
static int par_[MAXN];
static int sz[MAXN], shp[MAXN];
static int chStart[MAXN], chCnt[MAXN], chFlat[MAXN];
static int pwv[MAXN][MAXN];

static int shpKey[MAXN][MAXN], shpKeyLen[MAXN];
static int K;

typedef struct {
    int s, pathLen, cnt, nH;
    unsigned char h[40];
} Trans;

static Trans transAll[MAXN][MAXN];
static int transCnt[MAXN];

/* ---------- 平面哈希表：状态（40 字节，补 63） -> arena 偏移 ---------- */
typedef struct { unsigned char key[40]; int off; } Slot;

static Slot *tab;
static size_t cap_, mask_, cnt_;

static unsigned long long hashKey(const unsigned char *k)
{
    unsigned long long h = 1469598103934665603ULL;
    for (int i = 0; i < 40; ++i) { h ^= k[i]; h *= 1099511628211ULL; }
    return h;
}

static void memoInit(size_t c)
{
    cap_ = 1;
    while (cap_ < c) cap_ <<= 1;
    mask_ = cap_ - 1;
    tab = (Slot *)malloc(sizeof(Slot) * cap_);
    for (size_t i = 0; i < cap_; ++i) tab[i].off = -1;
    cnt_ = 0;
}

static void memoGrow(void)
{
    Slot *old = tab;
    size_t oldCap = cap_;
    cap_ <<= 1;
    mask_ = cap_ - 1;
    tab = (Slot *)malloc(sizeof(Slot) * cap_);
    for (size_t i = 0; i < cap_; ++i) tab[i].off = -1;
    for (size_t i = 0; i < oldCap; ++i) {
        if (old[i].off < 0) continue;
        size_t pos = (size_t)hashKey(old[i].key) & mask_;
        while (tab[pos].off >= 0) pos = (pos + 1) & mask_;
        tab[pos] = old[i];
    }
    free(old);
}

static int memoFind(const unsigned char *k)
{
    size_t pos = (size_t)hashKey(k) & mask_;
    while (tab[pos].off >= 0) {
        if (memcmp(tab[pos].key, k, 40) == 0) return (int)pos;
        pos = (pos + 1) & mask_;
    }
    return -(int)pos - 1;
}

static void memoInsert(const unsigned char *k, int off)
{
    if ((cnt_ + 1) * 4 >= cap_ * 3) memoGrow();
    size_t pos = (size_t)hashKey(k) & mask_;
    while (tab[pos].off >= 0) {
        if (memcmp(tab[pos].key, k, 40) == 0) return;
        pos = (pos + 1) & mask_;
    }
    memcpy(tab[pos].key, k, 40);
    tab[pos].off = off;
    cnt_++;
}

/* ---------- arena ---------- */
static int *arena;
static size_t arenaSz, arenaCap;

static void arenaPush(int v)
{
    if (arenaSz == arenaCap) {
        arenaCap = arenaCap ? arenaCap * 2 : 1024;
        arena = (int *)realloc(arena, sizeof(int) * arenaCap);
    }
    arena[arenaSz++] = v;
}

static int solve(const unsigned char *st, int L, int tot)
{
    unsigned char k0[40];
    memcpy(k0, st, (size_t)L);
    for (int i = L; i < 40; ++i) k0[i] = 63;

    int idx = memoFind(k0);
    if (idx >= 0) return tab[idx].off;

    int len = (tot < n ? tot : n) + 1;
    int off;
    if (len == 1) {
        off = (int)arenaSz;
        arenaPush(1);
    } else {
        int g[41];
        for (int d = 0; d < len; ++d) g[d] = 0;
        g[0] = 1;
        int i = 0;
        while (i < L) {
            int gid = st[i];
            int j = i;
            while (j < L && st[j] == gid) ++j;
            int m = j - i;
            for (int ti = 0; ti < transCnt[gid]; ++ti) {
                Trans *tr = &transAll[gid][ti];
                unsigned char nm[40];
                int len2 = 0, a = 0, b = 0;
                while (a < L && b < tr->nH) {
                    if (a == i) { a++; continue; }
                    if (st[a] <= tr->h[b]) nm[len2++] = st[a++];
                    else nm[len2++] = tr->h[b++];
                }
                while (a < L) { if (a == i) { a++; continue; } nm[len2++] = st[a++]; }
                while (b < tr->nH) nm[len2++] = tr->h[b++];

                int tot2 = tot - tr->pathLen;
                int off2 = solve(nm, len2, tot2);
                int len2v = (tot2 < n ? tot2 : n) + 1;
                long long coef = (long long)m * tr->cnt % MOD;
                int upto = (len - 1 < len2v) ? len - 1 : len2v;
                for (int d = 1; d <= upto; ++d) {
                    long long add = coef * pwv[d][tr->s] % MOD * arena[off2 + d - 1] % MOD;
                    int nv = g[d] + (int)add;
                    if (nv >= MOD) nv -= MOD;
                    g[d] = nv;
                }
            }
            i = j;
        }
        off = (int)arenaSz;
        for (int d = 0; d < len; ++d) arenaPush(g[d]);
    }
    memoInsert(k0, off);
    return off;
}

static int cmpInt(const void *x, const void *y)
{
    int a = *(const int *)x, b = *(const int *)y;
    return a < b ? -1 : (a > b ? 1 : 0);
}

static long long modpow(long long b, long long e)
{
    long long r = 1 % MOD;
    b %= MOD;
    while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; }
    return r;
}

int main(void)
{
    if (scanf("%d", &n) != 1) return 0;

    for (int i = 2; i <= n; ++i) scanf("%d", &par_[i]);
    long long c[MAXN];
    for (int i = 1; i <= n; ++i) scanf("%lld", &c[i]);

    /* 孩子 CSR */
    for (int i = 1; i <= n; ++i) chCnt[i] = 0;
    for (int i = 2; i <= n; ++i) chCnt[par_[i]]++;
    int acc = 0;
    for (int i = 1; i <= n; ++i) { chStart[i] = acc; acc += chCnt[i]; }
    chStart[n + 1] = acc;
    {
        int *fillp = (int *)malloc(sizeof(int) * (size_t)(n + 2));
        memcpy(fillp, chStart, sizeof(int) * (size_t)(n + 2));
        for (int i = 2; i <= n; ++i) chFlat[fillp[par_[i]]++] = i;
        free(fillp);
    }

    for (int i = 1; i <= n; ++i) sz[i] = 1;
    for (int i = n; i >= 2; --i) sz[par_[i]] += sz[i];

    /* 同构子树形状编号 */
    K = 0;
    for (int i = n; i >= 1; --i) {
        int key[MAXN], kl = 0;
        for (int e = chStart[i]; e < chStart[i + 1]; ++e) key[kl++] = shp[chFlat[e]];
        qsort(key, (size_t)kl, sizeof(int), cmpInt);
        int found = -1;
        for (int g = 0; g < K; ++g) {
            if (shpKeyLen[g] != kl) continue;
            int ok = 1;
            for (int t = 0; t < kl; ++t) if (shpKey[g][t] != key[t]) { ok = 0; break; }
            if (ok) { found = g; break; }
        }
        if (found < 0) {
            found = K++;
            shpKeyLen[found] = kl;
            for (int t = 0; t < kl; ++t) shpKey[found][t] = key[t];
        }
        shp[i] = found;
    }

    for (int d = 1; d <= n; ++d)
        for (int s = 0; s <= n; ++s) pwv[d][s] = (int)modpow(c[d], s);

    /* 每个形状的聚合转移 */
    static int rep[MAXN];
    for (int g = 0; g < K; ++g) transCnt[g] = 0;
    /* 代表点：形状 g 的第一次出现（自底向上，等价于编号最小者即可） */
    for (int g = 0; g < K; ++g) {
        rep[g] = -1;
        for (int i = 1; i <= n; ++i) if (shp[i] == g) { rep[g] = i; break; }
        int r = rep[g];
        /* 子树 r 的所有点 */
        static int nodes[MAXN], stk[MAXN];
        int nc = 0, top = 0;
        stk[top++] = r;
        while (top) { int u = stk[--top]; nodes[nc++] = u; for (int e = chStart[u]; e < chStart[u + 1]; ++e) stk[top++] = chFlat[e]; }

        static int token[MAXN];
        for (int i = 0; i <= n; ++i) token[i] = 0;
        int tk = 0;
        for (int ni = 0; ni < nc; ++ni) {
            int u = nodes[ni];
            int path[MAXN], pl = 0, x = u;
            for (;;) { path[pl++] = x; if (x == r) break; x = par_[x]; }
            tk++;
            for (int p = 0; p < pl; ++p) token[path[p]] = tk;
            int H[MAXN], HL = 0;
            for (int p = 0; p < pl; ++p)
                for (int e = chStart[path[p]]; e < chStart[path[p] + 1]; ++e) {
                    int v = chFlat[e];
                    if (token[v] != tk) H[HL++] = shp[v];
                }
            qsort(H, (size_t)HL, sizeof(int), cmpInt);
            int s = sz[u];
            int found = -1;
            for (int t = 0; t < transCnt[g]; ++t) {
                if (transAll[g][t].s != s || transAll[g][t].nH != HL) continue;
                int ok = 1;
                for (int q = 0; q < HL; ++q) if (transAll[g][t].h[q] != (unsigned char)H[q]) { ok = 0; break; }
                if (ok) { found = t; break; }
            }
            if (found < 0) {
                found = transCnt[g]++;
                transAll[g][found].s = s;
                transAll[g][found].cnt = 0;
                transAll[g][found].nH = HL;
                int hsum = 0;
                for (int q = 0; q < HL; ++q) {
                    transAll[g][found].h[q] = (unsigned char)H[q];
                    hsum += sz[rep[H[q]]];
                }
                transAll[g][found].pathLen = sz[r] - hsum;
            }
            transAll[g][found].cnt++;
        }
    }

    memoInit(1 << 15);
    arenaCap = 1 << 12;
    arena = (int *)malloc(sizeof(int) * arenaCap);

    unsigned char S0[40];
    int L0 = 0, tot0 = 0;
    {
        int v[MAXN], vc = 0;
        for (int e = chStart[1]; e < chStart[1 + 1]; ++e) v[vc++] = shp[chFlat[e]];
        qsort(v, (size_t)vc, sizeof(int), cmpInt);
        L0 = vc;
        for (int i = 0; i < L0; ++i) S0[i] = (unsigned char)v[i];
        for (int i = 0; i < vc; ++i) tot0 += sz[rep[v[i]]];
    }

    int off0 = solve(S0, L0, tot0);
    long long ans = 0;
    int lim = (tot0 < n ? tot0 : n) + 1;
    for (int k = 1; k <= n; ++k) {
        int d = k - 1;
        if (d < lim)
            ans = (ans + (long long)pwv[k][n] * arena[off0 + d]) % MOD;
    }
    printf("%lld\n", ans % MOD);
    return 0;
}
