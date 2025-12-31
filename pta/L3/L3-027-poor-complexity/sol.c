/* L3-027 可怜的复杂度 —— 官方 DP 正解的 C11 版本
 * 与 sol.cpp 同一算法：子串分组 + 等价类划分状态 DP（interning + 转移缓存）
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef long long ll;
#define MOD 998244353LL

static ll pwM[128];

static ll pw(ll b, ll e) {
    b %= MOD;
    ll r = 1;
    while (e) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

/* ---------------- 通用整数哈希表 ---------------- */
typedef struct {
    int cap, cnt;
    int *keys;
    ll *vals;
    unsigned char *used;
} Map;

static void map_init(Map *mp) {
    mp->cap = 16;
    mp->cnt = 0;
    mp->keys = (int *)malloc(sizeof(int) * 16);
    mp->vals = (ll *)malloc(sizeof(ll) * 16);
    mp->used = (unsigned char *)calloc(16, 1);
}

static void map_free(Map *mp) {
    free(mp->keys);
    free(mp->vals);
    free(mp->used);
}

static void map_rehash(Map *mp, int ncap) {
    int *ok = mp->keys, *nk = (int *)malloc(sizeof(int) * (size_t)ncap);
    ll *ov = mp->vals, *nv = (ll *)malloc(sizeof(ll) * (size_t)ncap);
    unsigned char *ou = mp->used, *nu = (unsigned char *)calloc((size_t)ncap, 1);
    for (int i = 0; i < mp->cap; i++) {
        if (!ou[i]) continue;
        int k = ok[i];
        unsigned h = (unsigned)k * 2654435761u;
        int j = (int)(h & (unsigned)(ncap - 1));
        while (nu[j]) j = (j + 1) & (ncap - 1);
        nu[j] = 1;
        nk[j] = k;
        nv[j] = ov[i];
    }
    free(ok); free(ov); free(ou);
    mp->keys = nk; mp->vals = nv; mp->used = nu; mp->cap = ncap;
}

static void map_add(Map *mp, int key, ll val) {
    if ((mp->cnt + 1) * 2 >= mp->cap) map_rehash(mp, mp->cap * 2);
    unsigned h = (unsigned)key * 2654435761u;
    int i = (int)(h & (unsigned)(mp->cap - 1));
    while (mp->used[i] && mp->keys[i] != key) i = (i + 1) & (mp->cap - 1);
    if (!mp->used[i]) {
        mp->used[i] = 1;
        mp->keys[i] = key;
        mp->vals[i] = val;
        mp->cnt++;
    } else {
        mp->vals[i] = (mp->vals[i] + val) % MOD;
    }
}

/* ---------------- 划分状态池 ---------------- */
typedef struct {
    int *d;
    int *id;
    int cnt, cap;
} Trans;

typedef struct {
    int L;
    int cap, cnt;
    int *tab;             /* 存 id，空位为 -1 */
    unsigned char *pats;  /* cnt * L */
    int *ncls;
    Trans *tr;
} Pool;

static unsigned fnv(const unsigned char *s, int L) {
    unsigned h = 2166136261u;
    for (int i = 0; i < L; i++) {
        h ^= s[i];
        h *= 16777619u;
    }
    return h;
}

static void pool_init(Pool *P, int L) {
    P->L = L;
    P->cap = 64;
    P->cnt = 0;
    P->tab = (int *)malloc(sizeof(int) * 64);
    for (int i = 0; i < 64; i++) P->tab[i] = -1;
    P->pats = NULL;
    P->ncls = NULL;
    P->tr = NULL;
}

static void pool_rehash(Pool *P, int ncap) {
    free(P->tab);
    P->tab = (int *)malloc(sizeof(int) * (size_t)ncap);
    for (int i = 0; i < ncap; i++) P->tab[i] = -1;
    P->cap = ncap;
    for (int id = 0; id < P->cnt; id++) {
        unsigned h = fnv(P->pats + (size_t)id * (size_t)P->L, P->L);
        int j = (int)(h & (unsigned)(ncap - 1));
        while (P->tab[j] != -1) j = (j + 1) & (ncap - 1);
        P->tab[j] = id;
    }
}

static int pool_intern(Pool *P, const unsigned char *s) {
    unsigned h = fnv(s, P->L);
    int i = (int)(h & (unsigned)(P->cap - 1));
    while (P->tab[i] != -1) {
        if (memcmp(P->pats + (size_t)P->tab[i] * (size_t)P->L, s, (size_t)P->L) == 0)
            return P->tab[i];
        i = (i + 1) & (P->cap - 1);
    }
    int id = P->cnt++;
    P->pats = (unsigned char *)realloc(P->pats, (size_t)P->cnt * (size_t)P->L);
    memcpy(P->pats + (size_t)id * (size_t)P->L, s, (size_t)P->L);
    P->ncls = (int *)realloc(P->ncls, sizeof(int) * (size_t)P->cnt);
    int c = 0;
    for (int k = 0; k < P->L; k++) if (s[k] == (unsigned char)k) c++;
    P->ncls[id] = c;
    P->tr = (Trans *)realloc(P->tr, sizeof(Trans) * (size_t)P->cnt);
    P->tr[id].d = NULL;
    P->tr[id].id = NULL;
    P->tr[id].cnt = 0;
    P->tr[id].cap = 0;
    P->tab[i] = id;
    if (P->cnt * 2 >= P->cap) pool_rehash(P, P->cap * 2);
    return id;
}

static int pool_shift(Pool *P, int base, int d) {
    Trans *tr = &P->tr[base];
    for (int i = 0; i < tr->cnt; i++)
        if (tr->d[i] == d) return tr->id[i];

    unsigned char *s = (unsigned char *)malloc((size_t)P->L);
    memcpy(s, P->pats + (size_t)base * (size_t)P->L, (size_t)P->L);
    for (int i = 0; i + d < P->L; i++) {
        int a = s[i], b = s[i + d];
        if (a == b) continue;
        if (a > b) { int t = a; a = b; b = t; }
        for (int k = 0; k < P->L; k++) if (s[k] == (unsigned char)b) s[k] = (unsigned char)a;
    }
    int id = pool_intern(P, s);
    free(s);

    tr = &P->tr[base];              /* intern 可能 realloc，必须重新取引用 */
    if (tr->cnt == tr->cap) {
        tr->cap = tr->cap ? tr->cap * 2 : 4;
        tr->d = (int *)realloc(tr->d, sizeof(int) * (size_t)tr->cap);
        tr->id = (int *)realloc(tr->id, sizeof(int) * (size_t)tr->cap);
    }
    tr->d[tr->cnt] = d;
    tr->id[tr->cnt] = id;
    tr->cnt++;
    return id;
}

static void pool_free(Pool *P) {
    for (int i = 0; i < P->cnt; i++) {
        free(P->tr[i].d);
        free(P->tr[i].id);
    }
    free(P->tr);
    free(P->pats);
    free(P->ncls);
    free(P->tab);
}

/* ---------------- 单个子串组 ---------------- */
static ll invPw[128];

static ll solve_group(int n, int L, const int *occ, int t) {
    Pool P;
    pool_init(&P, L);

    unsigned char *full = (unsigned char *)malloc((size_t)L);
    for (int i = 0; i < L; i++) full[i] = (unsigned char)i;
    int fullId = pool_intern(&P, full);
    free(full);

    Map *dp = (Map *)calloc((size_t)t, sizeof(Map));
    for (int i = 0; i < t; i++) map_init(&dp[i]);

    ll ans = 0;
    for (int j = 0; j < t; j++) {
        map_add(&dp[j], fullId, pwM[n]);

        for (int i = 0; i < dp[j].cap; i++) {
            if (!dp[j].used[i]) continue;
            ans = (ans + dp[j].vals[i]) % MOD;
        }

        for (int k = j + 1; k < t; k++) {
            int d = occ[k] - occ[j];
            int dcov = L < d ? L : d;
            if (d >= L) {
                ll g = (MOD - invPw[L]) % MOD;
                for (int i = 0; i < dp[j].cap; i++) {
                    if (!dp[j].used[i]) continue;
                    map_add(&dp[k], dp[j].keys[i], dp[j].vals[i] * g % MOD);
                }
            } else {
                for (int i = 0; i < dp[j].cap; i++) {
                    if (!dp[j].used[i]) continue;
                    int sid = dp[j].keys[i];
                    ll val = dp[j].vals[i];
                    int ns = pool_shift(&P, sid, d);
                    int merged = P.ncls[sid] - P.ncls[ns];
                    ll g = (MOD - invPw[dcov] * invPw[merged] % MOD) % MOD;
                    map_add(&dp[k], ns, val * g % MOD);
                }
            }
        }
    }

    for (int i = 0; i < t; i++) map_free(&dp[i]);
    free(dp);
    pool_free(&P);
    return ans;
}

/* ---------------- 子串分组 ---------------- */
typedef struct { int a, L; } Sub;
static int *g_rank;
static int g_n;

static int cmp_sub(const void *pa, const void *pb) {
    const Sub *x = (const Sub *)pa, *y = (const Sub *)pb;
    int L = x->L < y->L ? x->L : y->L;
    for (int i = 0; i < L; i++) {
        int vx = g_rank[x->a + i], vy = g_rank[y->a + i];
        if (vx != vy) return vx < vy ? -1 : 1;
    }
    if (x->L != y->L) return x->L < y->L ? -1 : 1;
    return 0;
}

static int cmp_ll(const void *pa, const void *pb) {
    ll x = *(const ll *)pa, y = *(const ll *)pb;
    return x < y ? -1 : (x > y ? 1 : 0);
}

static int cmp_int(const void *pa, const void *pb) {
    int x = *(const int *)pa, y = *(const int *)pb;
    return x < y ? -1 : (x > y ? 1 : 0);
}

int main(void) {
    int T;
    if (scanf("%d", &T) != 1) return 0;

    while (T-- > 0) {
        int n;
        ll m;
        if (scanf("%d %lld", &n, &m) != 2) return 0;
        ll *x = (ll *)malloc(sizeof(ll) * (size_t)n);
        for (int i = 0; i < n; i++) scanf("%lld", &x[i]);

        pwM[0] = 1;
        for (int i = 1; i <= n; i++) pwM[i] = pwM[i - 1] * (m % MOD) % MOD;

        ll *sx = (ll *)malloc(sizeof(ll) * (size_t)n);
        memcpy(sx, x, sizeof(ll) * (size_t)n);
        qsort(sx, (size_t)n, sizeof(ll), cmp_ll);
        int un = 0;
        for (int i = 0; i < n; i++) if (i == 0 || sx[i] != sx[i - 1]) sx[un++] = sx[i];

        int *r = (int *)malloc(sizeof(int) * (size_t)n);
        for (int i = 0; i < n; i++) {
            int lo = 0, hi = un - 1;
            while (lo < hi) {
                int mid = (lo + hi) >> 1;
                if (sx[mid] < x[i]) lo = mid + 1; else hi = mid;
            }
            r[i] = lo;
        }

        int total = n * (n + 1) / 2;
        Sub *subs = (Sub *)malloc(sizeof(Sub) * (size_t)total);
        int cnt = 0;
        for (int a = 0; a < n; a++)
            for (int b = a; b < n; b++) {
                subs[cnt].a = a;
                subs[cnt].L = b - a + 1;
                cnt++;
            }

        g_rank = r;
        g_n = n;
        qsort(subs, (size_t)cnt, sizeof(Sub), cmp_sub);

        ll invM = pw(m, MOD - 2);
        invPw[0] = 1;
        for (int i = 1; i <= n + 1; i++) invPw[i] = invPw[i - 1] * invM % MOD;

        ll ans = 0;
        int *occ = (int *)malloc(sizeof(int) * (size_t)n);
        int i = 0;
        while (i < cnt) {
            int j = i + 1;
            while (j < cnt && subs[j].L == subs[i].L &&
                   memcmp(r + subs[j].a, r + subs[i].a, sizeof(int) * (size_t)subs[i].L) == 0)
                j++;
            int t = 0;
            for (int k = i; k < j; k++) occ[t++] = subs[k].a;
            qsort(occ, (size_t)t, sizeof(int), cmp_int);
            ans = (ans + solve_group(n, subs[i].L, occ, t)) % MOD;
            i = j;
        }

        printf("%lld\n", ans);
        free(x); free(sx); free(r); free(subs); free(occ);
    }
    return 0;
}
