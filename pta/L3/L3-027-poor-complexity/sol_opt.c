// L3-3 可怜的复杂度 —— 优化版 C11 对照实现
//
// 与 sol_opt.cpp 同一套容斥 DP 与优化：
//   * 按 k 复用状态自动机；
//   * 单次出现的窗口直接贡献 m^n；
//   * d >= k 的转移用前缀和；
//   * DP 内层不再乘 invpow，最后按最终等价类数统一修正。
//
// 编译：gcc -O2 -std=c11 -o sol_opt_c sol_opt.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MOD 998244353
#define MAXN 105
#define MAXT 105
#define MAXST 336

typedef long long ll;

static int dp[2][MAXT][MAXST];
static unsigned short seen[2][MAXT][MAXST];
static unsigned short active[2][MAXT][MAXST];
static int activeCnt[2][MAXT];

static int preS[2][MAXST];
static unsigned short preSeen[2][MAXST];
static unsigned short preAct[2][MAXST];
static int preCnt[2];

static unsigned short epoch = 0;

typedef struct {
    int k;

    unsigned char *data;
    int data_len, data_cap;

    unsigned char *classes;
    int class_len, class_cap;

    short **to;
    int *to_len, *to_cap;

    int hsize;
    unsigned *hkey;
    int *hval;

    unsigned char buf[MAXN];
} Pool;

static Pool *pools[MAXN];
static int poolInit[MAXN];

static ll mod_pow(ll a, ll e) {
    ll r = 1;
    a %= MOD;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

static void *xmalloc(size_t n) {
    void *p = malloc(n ? n : 1);
    if (!p) exit(1);
    return p;
}

static void *xrealloc(void *p, size_t n) {
    void *q = realloc(p, n ? n : 1);
    if (!q) exit(1);
    return q;
}

static unsigned pool_hash(Pool *p, const unsigned char *v) {
    unsigned h = 2166136261u ^ (unsigned)p->k;
    int i = 0, k = p->k;
    while (i + 8 <= k) {
        uint64_t x;
        memcpy(&x, v + i, 8);
        h ^= (unsigned)x;
        h *= 16777619u;
        h ^= h >> 15;
        h ^= (unsigned)(x >> 32);
        h *= 16777619u;
        h ^= h >> 13;
        i += 8;
    }
    if (i < k) {
        uint64_t x = 0;
        memcpy(&x, v + i, (size_t)(k - i));
        h ^= (unsigned)x;
        h *= 16777619u;
        h ^= h >> 16;
    }
    return h;
}

static const unsigned char *pool_state(Pool *p, int sid) {
    return p->data + (size_t)sid * p->k;
}

static Pool *pool_new(int k) {
    Pool *p = (Pool *)xmalloc(sizeof(Pool));
    memset(p, 0, sizeof(*p));
    p->k = k;

    p->to = (short **)xmalloc((size_t)k * sizeof(short *));
    p->to_len = (int *)xmalloc((size_t)k * sizeof(int));
    p->to_cap = (int *)xmalloc((size_t)k * sizeof(int));
    memset(p->to, 0, (size_t)k * sizeof(short *));
    memset(p->to_len, 0, (size_t)k * sizeof(int));
    memset(p->to_cap, 0, (size_t)k * sizeof(int));

    p->hsize = 64;
    p->hkey = (unsigned *)xmalloc((size_t)p->hsize * sizeof(unsigned));
    p->hval = (int *)xmalloc((size_t)p->hsize * sizeof(int));
    for (int i = 0; i < p->hsize; ++i) p->hval[i] = -1;

    return p;
}

static void pool_rehash(Pool *p, int ns) {
    p->hsize = ns;
    p->hkey = (unsigned *)xrealloc(p->hkey, (size_t)ns * sizeof(unsigned));
    p->hval = (int *)xrealloc(p->hval, (size_t)ns * sizeof(int));
    for (int i = 0; i < ns; ++i) p->hval[i] = -1;

    int mask = ns - 1;
    for (int sid = 0; sid < p->class_len; ++sid) {
        unsigned h = pool_hash(p, pool_state(p, sid));
        int q = (int)(h & (unsigned)mask);
        while (p->hval[q] != -1) q = (q + 1) & mask;
        p->hkey[q] = h;
        p->hval[q] = sid;
    }
}

static int pool_add(Pool *p, const unsigned char *v) {
    unsigned h = pool_hash(p, v);
    int mask = p->hsize - 1;
    int pos = (int)(h & (unsigned)mask);

    while (p->hval[pos] != -1) {
        if (p->hkey[pos] == h) {
            int sid = p->hval[pos];
            if (memcmp(pool_state(p, sid), v, (size_t)p->k) == 0)
                return sid;
        }
        pos = (pos + 1) & mask;
    }

    int sid = p->class_len;
    int k = p->k;

    int c = 0;
    for (int i = 0; i < k; ++i) {
        int z = (int)v[i] + 1;
        if (z > c) c = z;
    }

    if (p->data_len + k > p->data_cap) {
        int nc = p->data_cap ? p->data_cap * 2 : 64;
        while (nc < p->data_len + k) nc *= 2;
        p->data_cap = nc;
        p->data = (unsigned char *)xrealloc(p->data, (size_t)nc);
    }
    memcpy(p->data + p->data_len, v, (size_t)k);
    p->data_len += k;

    if (p->class_len + 1 > p->class_cap) {
        int nc = p->class_cap ? p->class_cap * 2 : 64;
        while (nc < p->class_len + 1) nc *= 2;
        p->class_cap = nc;
        p->classes = (unsigned char *)xrealloc(p->classes, (size_t)nc);
    }
    p->classes[p->class_len++] = (unsigned char)c;

    for (int d = 0; d < k; ++d) {
        if (p->to_len[d] + 1 > p->to_cap[d]) {
            int nc = p->to_cap[d] ? p->to_cap[d] * 2 : 64;
            while (nc < p->to_len[d] + 1) nc *= 2;
            p->to_cap[d] = nc;
            p->to[d] = (short *)xrealloc(p->to[d], (size_t)nc * sizeof(short));
        }
        p->to[d][p->to_len[d]++] = -1;
    }

    if ((sid + 1) * 10 >= p->hsize * 7) {
        pool_rehash(p, p->hsize * 2);
    } else {
        p->hkey[pos] = h;
        p->hval[pos] = sid;
    }
    return sid;
}

static int pool_discrete(Pool *p) {
    int k = p->k;
    for (int i = 0; i < k; ++i) p->buf[i] = (unsigned char)i;
    return pool_add(p, p->buf);
}

static int pool_go(Pool *p, int sid, int d) {
    if (d == 0 || d >= p->k) return sid;

    int cached = p->to[d][sid];
    if (cached != -1) return cached;

    int k = p->k;
    int c = p->classes[sid];

    unsigned char s[MAXN];
    memcpy(s, pool_state(p, sid), (size_t)k);

    int par[MAXN];
    for (int r = 0; r < d; ++r) par[r] = r;

    int firstRes[MAXN];
    for (int i = 0; i < c; ++i) firstRes[i] = -1;

    int r = 0;
    for (int i = 0; i < k; ++i) {
        int l = (int)s[i];
        if (firstRes[l] == -1) {
            firstRes[l] = r;
        } else {
            int a = firstRes[l], b = r;
            while (par[a] != a) {
                par[a] = par[par[a]];
                a = par[a];
            }
            while (par[b] != b) {
                par[b] = par[par[b]];
                b = par[b];
            }
            if (a != b) par[a] = b;
        }
        if (++r == d) r = 0;
    }

    int rootLabel[MAXN];
    for (int i = 0; i < d; ++i) rootLabel[i] = -1;

    unsigned char lab[MAXN];
    int cnt = 0;
    for (int x = 0; x < d; ++x) {
        int a = x;
        while (par[a] != a) {
            par[a] = par[par[a]];
            a = par[a];
        }
        if (rootLabel[a] == -1) rootLabel[a] = cnt++;
        lab[x] = (unsigned char)rootLabel[a];
    }

    r = 0;
    for (int i = 0; i < k; ++i) {
        p->buf[i] = lab[r];
        if (++r == d) r = 0;
    }

    int nid = pool_add(p, p->buf);
    p->to[d][sid] = (short)nid;
    return nid;
}

static void pool_shrink(Pool *p) {
    int minimal = 64;
    while (minimal * 7 < (p->class_len + 1) * 10) minimal <<= 1;
    if (minimal < p->hsize) pool_rehash(p, minimal);

    p->data_cap = p->data_len;
    p->data = (unsigned char *)xrealloc(p->data, (size_t)p->data_len);
    p->class_cap = p->class_len;
    p->classes = (unsigned char *)xrealloc(p->classes, (size_t)p->class_len);

    for (int d = 0; d < p->k; ++d) {
        p->to_cap[d] = p->to_len[d];
        p->to[d] = (short *)xrealloc(p->to[d],
                                     (size_t)p->to_len[d] * sizeof(short));
    }
    p->hkey = (unsigned *)xrealloc(p->hkey,
                                   (size_t)p->hsize * sizeof(unsigned));
    p->hval = (int *)xrealloc(p->hval, (size_t)p->hsize * sizeof(int));
}

static inline void add_cell(unsigned short ep, int p, int j, int st, int v) {
    if (seen[p][j][st] != ep) {
        seen[p][j][st] = ep;
        dp[p][j][st] = v;
        int ac = activeCnt[p][j];
        active[p][j][ac] = (unsigned short)st;
        activeCnt[p][j] = ac + 1;
    } else {
        int z = dp[p][j][st] + v;
        if (z >= MOD) z -= MOD;
        dp[p][j][st] = z;
    }
}

static inline void pre_add(unsigned short ep, int p, int st, int v) {
    if (preSeen[p][st] != ep) {
        preSeen[p][st] = ep;
        preS[p][st] = v;
        int c = preCnt[p];
        preAct[p][c] = (unsigned short)st;
        preCnt[p] = c + 1;
    } else {
        int z = preS[p][st] + v;
        if (z >= MOD) z -= MOD;
        preS[p][st] = z;
    }
}

static int *g_x;
static int g_k;

static int cmp_start(const void *A, const void *B) {
    int a = *(const int *)A, b = *(const int *)B;
    int c = memcmp(g_x + a, g_x + b, (size_t)g_k * sizeof(int));
    if (c != 0) return c;
    return (a > b) - (a < b);
}

static int cmp_int(const void *A, const void *B) {
    int a = *(const int *)A, b = *(const int *)B;
    return (a > b) - (a < b);
}

int main(void) {
    for (int i = 0; i < MAXN; ++i) poolInit[i] = -1;

    int T;
    if (scanf("%d", &T) != 1) return 0;

    while (T--) {
        int n;
        ll m;
        if (scanf("%d %lld", &n, &m) != 2) return 1;

        int *x = (int *)xmalloc((size_t)n * sizeof(int));
        for (int i = 0; i < n; ++i)
            if (scanf("%d", &x[i]) != 1) return 1;

        int mm = (int)(m % MOD);
        if (mm == 0) {
            puts("0");
            free(x);
            continue;
        }

        int *powm = (int *)xmalloc((size_t)(n + 2) * sizeof(int));
        int *invpow = (int *)xmalloc((size_t)(n + 2) * sizeof(int));
        powm[0] = invpow[0] = 1;

        int invm = (int)mod_pow(mm, MOD - 2);
        for (int i = 1; i <= n + 1; ++i) {
            powm[i] = (int)((ll)powm[i - 1] * mm % MOD);
            invpow[i] = (int)((ll)invpow[i - 1] * invm % MOD);
        }

        int ans = 0;

        for (int k = 1; k <= n; ++k) {
            int cnt = n - k + 1;

            int *ord = (int *)xmalloc((size_t)cnt * sizeof(int));
            for (int i = 0; i < cnt; ++i) ord[i] = i;

            g_x = x;
            g_k = k;
            qsort(ord, (size_t)cnt, sizeof(int), cmp_start);

            if (!pools[k]) pools[k] = pool_new(k);
            Pool *pool = pools[k];

            if (poolInit[k] == -1)
                poolInit[k] = pool_discrete(pool);
            int init = poolInit[k];

            int occ[MAXN];

            for (int L = 0; L < cnt;) {
                int R = L + 1;
                while (R < cnt &&
                       memcmp(x + ord[L], x + ord[R],
                              (size_t)k * sizeof(int)) == 0) {
                    ++R;
                }

                int t = R - L;
                if (t == 1) {
                    ans += powm[n];
                    if (ans >= MOD) ans -= MOD;
                    L = R;
                    continue;
                }

                for (int i = 0; i < t; ++i) occ[i] = ord[L + i];
                qsort(occ, (size_t)t, sizeof(int), cmp_int);

                ++epoch;
                preCnt[0] = preCnt[1] = 0;
                for (int p = 0; p < 2; ++p)
                    for (int j = 0; j < t; ++j)
                        activeCnt[p][j] = 0;

                int iloc = init;
                int ptr = 0;

                for (int j = 0; j < t; ++j) {
                    add_cell(epoch, 1, j, iloc, powm[occ[j] + k]);

                    while (ptr < j && occ[ptr] + k <= occ[j]) {
                        int invLeft = invpow[occ[ptr]];

                        for (int p = 0; p < 2; ++p) {
                            int ac = activeCnt[p][ptr];
                            for (int z = 0; z < ac; ++z) {
                                int st = active[p][ptr][z];
                                int val = dp[p][ptr][st];
                                if (!val) continue;

                                int nv = (int)((ll)val * invLeft % MOD);
                                pre_add(epoch, p, st, nv);
                            }
                        }
                        ++ptr;
                    }

                    if (ptr > 0) {
                        int fac = powm[occ[j] - k];

                        for (int q = 0; q < 2; ++q) {
                            int p = q ^ 1;
                            int pc = preCnt[q];
                            for (int z = 0; z < pc; ++z) {
                                int st = preAct[q][z];
                                int val = preS[q][st];
                                if (!val) continue;

                                ll nv = (ll)val * fac % MOD;
                                if (nv) nv = MOD - nv;
                                add_cell(epoch, p, j, st, (int)nv);
                            }
                        }
                    }

                    for (int i = j - 1; i >= 0; --i) {
                        int d = occ[j] - occ[i];
                        if (d >= k) break;

                        for (int q = 0; q < 2; ++q) {
                            int ac = activeCnt[q][i];
                            if (!ac) continue;

                            int p = q ^ 1;
                            for (int z = 0; z < ac; ++z) {
                                int st = active[q][i][z];
                                int val = dp[q][i][st];
                                if (!val) continue;

                                int nid = pool->to[d][st];
                                if (nid == -1)
                                    nid = pool_go(pool, st, d);

                                ll nv = val;
                                if (nv) nv = MOD - nv;
                                add_cell(epoch, p, j, nid, (int)nv);
                            }
                        }
                    }
                }

                for (int i = 0; i < t; ++i) {
                    int right = n - (occ[i] + k);
                    int fac = powm[right];

                    for (int parity = 0; parity < 2; ++parity) {
                        int ac = activeCnt[parity][i];
                        for (int z = 0; z < ac; ++z) {
                            int st = active[parity][i][z];
                            int corr = invpow[k - pool->classes[st]];
                            ans = (ans + (ll)dp[parity][i][st] * fac % MOD * corr) % MOD;
                        }
                    }
                }

                L = R;
            }

            pool_shrink(pool);
            free(ord);
        }

        printf("%d\n", ans);
        free(powm);
        free(invpow);
        free(x);
    }

    return 0;
}
