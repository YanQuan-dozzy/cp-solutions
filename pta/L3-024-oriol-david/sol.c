/* L3-024 Oriol 和 David —— 与 sol.cpp 逐位一致的 C11 版本
 * 关键点：mt19937 与 libstdc++ std::shuffle（GCC 16 的“成对洗牌 + Lemire 采样”）
 *        必须原样复刻，否则随机轨迹不同、输出无法对齐。
 */
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdint.h>

typedef struct { double x, y; } Pt;

static Pt pts[20];
static Pt so, sd;

static double dis(Pt a, Pt b) {
    double dx = a.x - b.x, dy = a.y - b.y;
    return sqrt(dx * dx + dy * dy);
}

/* ---------------- mt19937 ---------------- */
static uint32_t mt[624];
static int mti = 624;

static void mt_seed(uint32_t s) {
    mt[0] = s;
    for (int i = 1; i < 624; ++i)
        mt[i] = 1812433253u * (mt[i - 1] ^ (mt[i - 1] >> 30)) + (uint32_t)i;
    mti = 624;
}

static uint32_t mt_next(void) {
    if (mti >= 624) {
        for (int i = 0; i < 624; ++i) {
            uint32_t y = (mt[i] & 0x80000000u) | (mt[(i + 1) % 624] & 0x7fffffffu);
            mt[i] = mt[(i + 397) % 624] ^ (y >> 1) ^ ((y & 1u) ? 0x9908B0DFu : 0u);
        }
        mti = 0;
    }
    uint32_t y = mt[mti++];
    y ^= y >> 11;
    y ^= (y << 7) & 0x9D2C5680u;
    y ^= (y << 15) & 0xEFC60000u;
    y ^= y >> 18;
    return y;
}

/* uniform_int_distribution{0, urange}，走 libstdc++ 的 Lemire 下采样分支 */
static uint32_t uniform_int(uint32_t urange) {
    uint32_t range = urange + 1u;
    uint64_t product = (uint64_t)mt_next() * (uint64_t)range;
    uint32_t low = (uint32_t)product;
    if (low < range) {
        uint32_t threshold = (uint32_t)(0u - range) % range;
        while (low < threshold) {
            product = (uint64_t)mt_next() * (uint64_t)range;
            low = (uint32_t)product;
        }
    }
    return (uint32_t)(product >> 32);
}

static void swap_int(int *a, int *b) { int t = *a; *a = *b; *b = t; }

/* std::shuffle（libstdc++，均匀分布快速分支） */
static void shuffle_ord(int *v, int n) {
    int i;
    if ((n & 1) == 0) {
        int d = (int)uniform_int(1u);
        swap_int(&v[1], &v[d]);
        i = 2;
    } else {
        i = 1;
    }
    while (i != n) {
        uint32_t sr = (uint32_t)(i + 1);
        uint32_t x = uniform_int(sr * (sr + 1u) - 1u);
        int first = (int)(x / (sr + 1u));
        int second = (int)(x % (sr + 1u));
        swap_int(&v[i], &v[first]); ++i;
        swap_int(&v[i], &v[second]); ++i;
    }
}

/* ---------------- 路线工具 ---------------- */
typedef struct {
    int o[20], on;
    int d[20], dn;
    double lo, ld;
} Sol;

static double mk(const Sol *a) { return a->lo > a->ld ? a->lo : a->ld; }

static double route_len(Pt st, const int *r, int k) {
    double s = 0;
    Pt cur = st;
    for (int i = 0; i < k; ++i) {
        s += dis(cur, pts[r[i]]);
        cur = pts[r[i]];
    }
    return s;
}

static void two_opt(Pt st, int *r, int k) {
    int improved = 1;
    while (improved) {
        improved = 0;
        for (int i = 0; i < k && !improved; ++i) {
            for (int j = i + 1; j < k; ++j) {
                Pt prev = (i == 0 ? st : pts[r[i - 1]]);
                double olde = dis(prev, pts[r[i]]);
                double newe = dis(prev, pts[r[j]]);
                if (j + 1 < k) {
                    olde += dis(pts[r[j]], pts[r[j + 1]]);
                    newe += dis(pts[r[i]], pts[r[j + 1]]);
                }
                if (newe + 1e-9 < olde) {
                    for (int a = i, b = j; a < b; ++a, --b) swap_int(&r[a], &r[b]);
                    improved = 1;
                    break;
                }
            }
        }
    }
}

static double ins_cost(Pt st, const int *r, int n, int pos, int x) {
    Pt prev = (pos == 0 ? st : pts[r[pos - 1]]);
    if (pos == n) return dis(prev, pts[x]);
    Pt nxt = pts[r[pos]];
    return dis(prev, pts[x]) + dis(pts[x], nxt) - dis(prev, nxt);
}

static double len_after_remove(const int *r, int n, Pt st, int idx, double cur_len) {
    Pt prev = (idx == 0 ? st : pts[r[idx - 1]]);
    Pt cur = pts[r[idx]];
    double olde = dis(prev, cur);
    double newe = 0;
    if (idx + 1 < n) {
        Pt nxt = pts[r[idx + 1]];
        olde += dis(cur, nxt);
        newe += dis(prev, nxt);
    }
    return cur_len - olde + newe;
}

static double len_after_insert(const int *r, int n, Pt st, int pos, int x, double cur_len) {
    Pt prev = (pos == 0 ? st : pts[r[pos - 1]]);
    if (pos == n) return cur_len + dis(prev, pts[x]);
    Pt nxt = pts[r[pos]];
    return cur_len - dis(prev, nxt) + dis(prev, pts[x]) + dis(pts[x], nxt);
}

static double len_after_replace(const int *r, int n, Pt st, int pos, int x, double cur_len) {
    Pt prev = (pos == 0 ? st : pts[r[pos - 1]]);
    Pt oldp = pts[r[pos]];
    double olde = dis(prev, oldp);
    double newe = dis(prev, pts[x]);
    if (pos + 1 < n) {
        Pt nxt = pts[r[pos + 1]];
        olde += dis(oldp, nxt);
        newe += dis(pts[x], nxt);
    }
    return cur_len - olde + newe;
}

static int better(double m, double s, double bm, double bs) {
    if (m + 1e-9 < bm) return 1;
    if (fabs(m - bm) <= 1e-9 && s + 1e-9 < bs) return 1;
    return 0;
}

/* ---------------- 初始解 ---------------- */
static Sol build_init(void) {
    int ord[20];
    for (int i = 0; i < 20; ++i) ord[i] = i;
    shuffle_ord(ord, 20);

    Sol a;
    a.on = a.dn = 0;
    a.lo = a.ld = 0;

    for (int k = 0; k < 20; ++k) {
        int x = ord[k];
        double bm = 1e100, bs = 1e100;
        int who = -1, pos = -1;

        for (int q = 0; q <= a.on; ++q) {
            double nlo = a.lo + ins_cost(so, a.o, a.on, q, x);
            double nm = nlo > a.ld ? nlo : a.ld;
            double ns = nlo + a.ld;
            if (better(nm, ns, bm, bs)) { bm = nm; bs = ns; who = 0; pos = q; }
        }
        for (int q = 0; q <= a.dn; ++q) {
            double nld = a.ld + ins_cost(sd, a.d, a.dn, q, x);
            double nm = a.lo > nld ? a.lo : nld;
            double ns = a.lo + nld;
            if (better(nm, ns, bm, bs)) { bm = nm; bs = ns; who = 1; pos = q; }
        }

        if (who == 0) {
            memmove(&a.o[pos + 1], &a.o[pos], sizeof(int) * (size_t)(a.on - pos));
            a.o[pos] = x;
            a.on++;
        } else {
            memmove(&a.d[pos + 1], &a.d[pos], sizeof(int) * (size_t)(a.dn - pos));
            a.d[pos] = x;
            a.dn++;
        }
        a.lo = route_len(so, a.o, a.on);
        a.ld = route_len(sd, a.d, a.dn);
    }
    return a;
}

/* ---------------- 局部搜索 ---------------- */
static void local_search(Sol *a) {
    two_opt(so, a->o, a->on);
    two_opt(sd, a->d, a->dn);
    a->lo = route_len(so, a->o, a->on);
    a->ld = route_len(sd, a->d, a->dn);

    int it = 0;
    while (it++ < 400) {
        double bm = mk(a), bs = a->lo + a->ld;
        int typ = -1, ai = -1, ap = -1, bj = -1;

        /* O -> D 单点搬移 */
        for (int i = 0; i < a->on; ++i) {
            double nlo = len_after_remove(a->o, a->on, so, i, a->lo);
            for (int q = 0; q <= a->dn; ++q) {
                double nld = len_after_insert(a->d, a->dn, sd, q, a->o[i], a->ld);
                double nm = nlo > nld ? nlo : nld;
                double ns = nlo + nld;
                if (better(nm, ns, bm, bs)) { bm = nm; bs = ns; typ = 0; ai = i; ap = q; }
            }
        }
        /* D -> O 单点搬移 */
        for (int j = 0; j < a->dn; ++j) {
            double nld = len_after_remove(a->d, a->dn, sd, j, a->ld);
            for (int q = 0; q <= a->on; ++q) {
                double nlo = len_after_insert(a->o, a->on, so, q, a->d[j], a->lo);
                double nm = nlo > nld ? nlo : nld;
                double ns = nlo + nld;
                if (better(nm, ns, bm, bs)) { bm = nm; bs = ns; typ = 1; ai = j; ap = q; }
            }
        }
        /* 跨路线单点交换 */
        for (int i = 0; i < a->on; ++i) {
            for (int j = 0; j < a->dn; ++j) {
                double nlo = len_after_replace(a->o, a->on, so, i, a->d[j], a->lo);
                double nld = len_after_replace(a->d, a->dn, sd, j, a->o[i], a->ld);
                double nm = nlo > nld ? nlo : nld;
                double ns = nlo + nld;
                if (better(nm, ns, bm, bs)) { bm = nm; bs = ns; typ = 2; ai = i; bj = j; }
            }
        }

        /* 2-opt* */
        int ko = a->on, kd = a->dn;
        double preO[21], sufO[21], preD[21], sufD[21];
        preO[0] = sufO[ko] = 0;
        preD[0] = sufD[kd] = 0;
        for (int i = 0; i < ko; ++i) {
            Pt prev = (i == 0 ? so : pts[a->o[i - 1]]);
            preO[i + 1] = preO[i] + dis(prev, pts[a->o[i]]);
        }
        for (int i = ko - 1; i >= 0; --i)
            sufO[i] = sufO[i + 1] + (i + 1 < ko ? dis(pts[a->o[i]], pts[a->o[i + 1]]) : 0.0);
        for (int j = 0; j < kd; ++j) {
            Pt prev = (j == 0 ? sd : pts[a->d[j - 1]]);
            preD[j + 1] = preD[j] + dis(prev, pts[a->d[j]]);
        }
        for (int j = kd - 1; j >= 0; --j)
            sufD[j] = sufD[j + 1] + (j + 1 < kd ? dis(pts[a->d[j]], pts[a->d[j + 1]]) : 0.0);

        for (int i = 0; i <= ko; ++i) {
            for (int j = 0; j <= kd; ++j) {
                if ((i == ko && j == kd) || (i == 0 && j == 0)) continue;
                double nlo, nld;
                if (j == kd) nlo = preO[i];
                else {
                    Pt last = (i == 0 ? so : pts[a->o[i - 1]]);
                    nlo = preO[i] + dis(last, pts[a->d[j]]) + sufD[j];
                }
                if (i == ko) nld = preD[j];
                else {
                    Pt last = (j == 0 ? sd : pts[a->d[j - 1]]);
                    nld = preD[j] + dis(last, pts[a->o[i]]) + sufO[i];
                }
                double nm = nlo > nld ? nlo : nld;
                double ns = nlo + nld;
                if (better(nm, ns, bm, bs)) { bm = nm; bs = ns; typ = 3; ai = i; bj = j; }
            }
        }

        if (typ == -1) break;

        if (typ == 0) {
            int x = a->o[ai];
            memmove(&a->o[ai], &a->o[ai + 1], sizeof(int) * (size_t)(a->on - ai - 1));
            a->on--;
            memmove(&a->d[ap + 1], &a->d[ap], sizeof(int) * (size_t)(a->dn - ap));
            a->d[ap] = x;
            a->dn++;
        } else if (typ == 1) {
            int x = a->d[ai];
            memmove(&a->d[ai], &a->d[ai + 1], sizeof(int) * (size_t)(a->dn - ai - 1));
            a->dn--;
            memmove(&a->o[ap + 1], &a->o[ap], sizeof(int) * (size_t)(a->on - ap));
            a->o[ap] = x;
            a->on++;
        } else if (typ == 2) {
            int t = a->o[ai]; a->o[ai] = a->d[bj]; a->d[bj] = t;
        } else {
            int no[20], nd[20];
            int nn = 0, mm = 0;
            for (int i = 0; i < ai; ++i) no[nn++] = a->o[i];
            for (int j = bj; j < kd; ++j) no[nn++] = a->d[j];
            for (int j = 0; j < bj; ++j) nd[mm++] = a->d[j];
            for (int i = ai; i < ko; ++i) nd[mm++] = a->o[i];
            memcpy(a->o, no, sizeof(int) * (size_t)nn);
            memcpy(a->d, nd, sizeof(int) * (size_t)mm);
            a->on = nn;
            a->dn = mm;
        }

        two_opt(so, a->o, a->on);
        two_opt(sd, a->d, a->dn);
        a->lo = route_len(so, a->o, a->on);
        a->ld = route_len(sd, a->d, a->dn);
    }
}

static void perturb(Sol *a) {
    int mode = (int)(mt_next() % 3u);
    if (mode == 0) {
        int useO = (int)(mt_next() & 1u);
        int *r = useO ? a->o : a->d;
        int k = useO ? a->on : a->dn;
        if (k >= 4) {
            int i = (int)(mt_next() % (uint32_t)k);
            int j = (int)(mt_next() % (uint32_t)k);
            if (i > j) swap_int(&i, &j);
            if (i < j)
                for (int x = i, y = j; x < y; ++x, --y) swap_int(&r[x], &r[y]);
        }
    } else if (mode == 1) {
        if (a->on > 1) {
            int i = (int)(mt_next() % (uint32_t)a->on);
            int x = a->o[i];
            memmove(&a->o[i], &a->o[i + 1], sizeof(int) * (size_t)(a->on - i - 1));
            a->on--;
            int q = (int)(mt_next() % (uint32_t)(a->dn + 1));
            memmove(&a->d[q + 1], &a->d[q], sizeof(int) * (size_t)(a->dn - q));
            a->d[q] = x;
            a->dn++;
        }
    } else {
        if (a->on > 0 && a->dn > 0) {
            /* C++ 里两个实参的求值顺序未指定；GCC 从右向左，故先取 d 的下标 */
            int j = (int)(mt_next() % (uint32_t)a->dn);
            int i = (int)(mt_next() % (uint32_t)a->on);
            int t = a->o[i]; a->o[i] = a->d[j]; a->d[j] = t;
        }
    }
}

int main(void) {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    mt_seed(1234567u);

    while (T-- > 0) {
        Sol ans[20];
        so.x = 7; so.y = 7;
        sd.x = 8; sd.y = 8;

        for (int g = 0; g < 20; ++g) {
            for (int i = 0; i < 20; ++i)
                scanf("%lf %lf", &pts[i].x, &pts[i].y);

            Sol best;
            best.on = best.dn = 0;
            best.lo = best.ld = 1e100;

            for (int r = 0; r < 32; ++r) {
                Sol cur = build_init();
                local_search(&cur);
                if (better(mk(&cur), cur.lo + cur.ld, mk(&best), best.lo + best.ld))
                    best = cur;
            }
            for (int t = 0; t < 32; ++t) {
                Sol cand = best;
                perturb(&cand);
                local_search(&cand);
                if (better(mk(&cand), cand.lo + cand.ld, mk(&best), best.lo + best.ld))
                    best = cand;
            }
            ans[g] = best;

            if (best.on > 0) so = pts[best.o[best.on - 1]];
            if (best.dn > 0) sd = pts[best.d[best.dn - 1]];
        }

        printf("20\n");
        for (int g = 0; g < 20; ++g) {
            printf("%d %d\n", ans[g].on, ans[g].dn);
            for (int i = 0; i < ans[g].on; ++i) {
                if (i) putchar(' ');
                printf("%d", ans[g].o[i]);
            }
            putchar('\n');
            for (int i = 0; i < ans[g].dn; ++i) {
                if (i) putchar(' ');
                printf("%d", ans[g].d[i]);
            }
            putchar('\n');
        }
    }
    return 0;
}
