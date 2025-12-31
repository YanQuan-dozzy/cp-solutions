/* L3-026 传送门 —— 与 sol.cpp 同算法的 C11 版本
 * Treap（带父指针、区间翻转）+ 有序集合（改为“键压缩 + 树状数组求前驱后继”）
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef long long ll;

#define MAXS 505000

static int lc[MAXS], rc[MAXS], par_[MAXS], sz[MAXS], Wt[MAXS];
static unsigned pri[MAXS];
static ll isum[MAXS], LP[MAXS], RP[MAXS];
static char rv[MAXS], cl[MAXS];
static int NN = 0;
static ll ans = 0;

static unsigned rstate = 2463534242u;
static unsigned rnd(void) {
    rstate ^= rstate << 13;
    rstate ^= rstate >> 17;
    rstate ^= rstate << 5;
    return rstate;
}

static void pull(int x) {
    int l = lc[x], r = rc[x];
    sz[x] = sz[l] + sz[r] + 1;
    ll a = RP[l], c = LP[r], wx = Wt[x];
    LP[x] = LP[l] ? LP[l] : (wx ? wx : LP[r]);
    RP[x] = RP[r] ? RP[r] : (wx ? wx : RP[l]);
    isum[x] = isum[l] + isum[r] + (wx ? (a * wx + wx * c) : (a * c));
}

static void apply_rev(int x) {
    if (!x) return;
    int t = lc[x]; lc[x] = rc[x]; rc[x] = t;
    ll u = LP[x]; LP[x] = RP[x]; RP[x] = u;
    rv[x] ^= 1;
}

static void push(int x) {
    if (rv[x]) {
        apply_rev(lc[x]);
        apply_rev(rc[x]);
        rv[x] = 0;
    }
}

static int root_of(int x) {
    while (par_[x]) x = par_[x];
    return x;
}

static int STK[MAXS];

static int get_rank(int x) {
    int t = 0, y = x;
    while (y) { STK[t++] = y; y = par_[y]; }
    for (int i = t - 1; i >= 0; i--) push(STK[i]);
    int r = sz[lc[x]];
    while (par_[x]) {
        int p = par_[x];
        if (rc[p] == x) r += sz[lc[p]] + 1;
        x = p;
    }
    return r;
}

static void split(int x, int k, int *a, int *b) {
    if (!x) { *a = *b = 0; return; }
    push(x);
    if (sz[lc[x]] >= k) {
        int A, B, t = lc[x];
        split(t, k, &A, &B);
        *a = A;
        lc[x] = B;
        if (B) par_[B] = x;
        *b = x;
        pull(*b);
        par_[*b] = 0;
    } else {
        int A, B, t = rc[x];
        split(t, k - sz[lc[x]] - 1, &A, &B);
        rc[x] = A;
        if (A) par_[A] = x;
        *a = x;
        *b = B;
        pull(*a);
        par_[*a] = 0;
    }
}

static int merge_(int a, int b) {
    if (!a) { if (b) par_[b] = 0; return b; }
    if (!b) { if (a) par_[a] = 0; return a; }
    if (pri[a] < pri[b]) {
        push(a);
        int t = merge_(rc[a], b);
        rc[a] = t;
        if (t) par_[t] = a;
        pull(a);
        par_[a] = 0;
        return a;
    } else {
        push(b);
        int t = merge_(a, lc[b]);
        lc[b] = t;
        if (t) par_[t] = b;
        pull(b);
        par_[b] = 0;
        return b;
    }
}

static ll C(int r) { return r ? isum[r] + (cl[r] ? LP[r] * RP[r] : 0) : 0; }

static void open_it(int r) {
    if (r && cl[r]) {
        ans -= C(r);
        cl[r] = 0;
        ans += C(r);
    }
}

static void close_it(int r) {
    if (r && !cl[r]) {
        ans -= C(r);
        cl[r] = 1;
        ans += C(r);
    }
}

static void split_top(int r, int k, int *a, int *b) {
    ans -= C(r);
    cl[r] = 0;
    split(r, k, a, b);
    if (*a) cl[*a] = 0;
    if (*b) cl[*b] = 0;
    ans += C(*a) + C(*b);
}

static int merge_top(int a, int b) {
    ans -= C(a) + C(b);
    int r = merge_(a, b);
    if (r) cl[r] = 0;
    ans += C(r);
    return r;
}

static void cut_edge(int u, int v) {
    int ru = root_of(u);
    int a1 = get_rank(u), b1 = get_rank(v);
    if (cl[ru]) {
        int s = sz[ru];
        if ((a1 == s - 1 && b1 == 0) || (b1 == s - 1 && a1 == 0)) { open_it(ru); return; }
        int k = (a1 < b1 ? a1 : b1) + 1, A, B;
        split_top(ru, k, &A, &B);
        merge_top(B, A);
    } else {
        int k = (a1 < b1 ? a1 : b1) + 1, A, B;
        split_top(ru, k, &A, &B);
    }
}

static void join_paths(int x, int y, int mid) {
    int rx = root_of(x);
    if (get_rank(x) != sz[rx] - 1) apply_rev(rx);
    int ry = root_of(y);
    if (get_rank(y) != 0) apply_rev(ry);
    rx = root_of(x);
    ry = root_of(y);
    if (rx == ry) {
        int nr = merge_top(mid, rx);
        close_it(nr);
    } else {
        int t = merge_top(rx, mid);
        merge_top(t, ry);
    }
}

/* ---------------- 键压缩 + 树状数组 ---------------- */
static unsigned long long *keys;
static int K;
static int *keyidx;          /* 每个操作两个键压缩后的下标 */
static int *epB, *epA;       /* 每个键对应端点的下/上半边节点 */
static int *bit;
static int bitn;

static void bit_add(int i, int v) {          /* i 为 0 基下标 */
    for (++i; i <= bitn; i += i & (-i)) bit[i] += v;
}
static int bit_sum(int i) {                  /* [0, i) 的活跃数 */
    int s = 0;
    for (; i > 0; i -= i & (-i)) s += bit[i];
    return s;
}
static int bit_kth(int k) {                  /* 第 k 个活跃元素（1 基），返回 0 基下标 */
    int pos = 0;
    int step = 1;
    while ((step << 1) <= bitn) step <<= 1;
    for (; step; step >>= 1) {
        if (pos + step <= bitn && bit[pos + step] < k) {
            pos += step;
            k -= bit[pos];
        }
    }
    return pos;                              /* 0 基下标 */
}

static int cmp_u64(const void *a, const void *b) {
    unsigned long long x = *(const unsigned long long *)a, y = *(const unsigned long long *)b;
    return x < y ? -1 : (x > y ? 1 : 0);
}

typedef struct { int a, b, y; } Trip;
static int cmp_trip(const void *pa, const void *pb) {
    const Trip *x = (const Trip *)pa, *y = (const Trip *)pb;
    if (x->a != y->a) return x->a < y->a ? -1 : 1;
    if (x->b != y->b) return x->b < y->b ? -1 : 1;
    if (x->y != y->y) return x->y < y->y ? -1 : 1;
    return 0;
}

/* 找高度 y 处 x 的下/上邻居节点（0 表示不存在） */
static void get_lu(int x, int idx, int *L, int *U) {
    int cnt = bit_sum(idx);              /* 下标 < idx 的活跃数 */
    *U = x; *L = x;                      /* 没有邻居时就是 P_x 自身 */
    if (cnt + 1 <= bit_sum(K)) {
        int j = bit_kth(cnt + 1);
        if (j >= 0 && j < K && (int)(keys[j] >> 32) == x) *U = epB[j];
    }
    if (cnt >= 1) {
        int j = bit_kth(cnt);
        if (j >= 0 && j < K && (int)(keys[j] >> 32) == x) *L = epA[j];
    }
}

int main(void) {
    int n, q;
    if (scanf("%d %d", &n, &q) != 2) return 0;

    char *oc = (char *)malloc((size_t)q);
    int *oa = (int *)malloc(sizeof(int) * (size_t)q);
    int *ob = (int *)malloc(sizeof(int) * (size_t)q);
    int *oy = (int *)malloc(sizeof(int) * (size_t)q);
    for (int i = 0; i < q; i++) {
        char buf[8];
        scanf("%7s %d %d %d", buf, &oa[i], &ob[i], &oy[i]);
        oc[i] = buf[0];
    }

    keys = (unsigned long long *)malloc(sizeof(unsigned long long) * (size_t)(2 * q));
    for (int i = 0; i < q; i++) {
        keys[2 * i] = ((unsigned long long)oa[i] << 32) | (unsigned)oy[i];
        keys[2 * i + 1] = ((unsigned long long)ob[i] << 32) | (unsigned)oy[i];
    }
    qsort(keys, (size_t)(2 * q), sizeof(unsigned long long), cmp_u64);
    K = 0;
    for (int i = 0; i < 2 * q; i++)
        if (i == 0 || keys[i] != keys[i - 1]) keys[K++] = keys[i];

    keyidx = (int *)malloc(sizeof(int) * (size_t)(2 * q));
    epB = (int *)calloc((size_t)K, sizeof(int));
    epA = (int *)calloc((size_t)K, sizeof(int));
    bit = (int *)calloc((size_t)K + 2, sizeof(int));
    bitn = K;

    for (int i = 0; i < q; i++) {
        unsigned long long ka = ((unsigned long long)oa[i] << 32) | (unsigned)oy[i];
        unsigned long long kb = ((unsigned long long)ob[i] << 32) | (unsigned)oy[i];
        int lo = 0, hi = K - 1;
        while (lo < hi) { int mid = (lo + hi) >> 1; if (keys[mid] < ka) lo = mid + 1; else hi = mid; }
        keyidx[2 * i] = lo;
        lo = 0; hi = K - 1;
        while (lo < hi) { int mid = (lo + hi) >> 1; if (keys[mid] < kb) lo = mid + 1; else hi = mid; }
        keyidx[2 * i + 1] = lo;
    }

    /* 传送门 (a,b,y) 的三元组压缩 */
    Trip *trips = (Trip *)malloc(sizeof(Trip) * (size_t)q);
    for (int i = 0; i < q; i++) { trips[i].a = oa[i]; trips[i].b = ob[i]; trips[i].y = oy[i]; }
    qsort(trips, (size_t)q, sizeof(Trip), cmp_trip);
    Trip *uniq = (Trip *)malloc(sizeof(Trip) * (size_t)q);
    int P = 0;
    for (int i = 0; i < q; i++)
        if (i == 0 || cmp_trip(&trips[i], &trips[i - 1]) != 0) uniq[P++] = trips[i];

    int (*ids)[4] = (int (*)[4])calloc((size_t)P, sizeof(int) * 4);

    for (int x = 1; x <= n; x++) {
        ++NN;
        sz[NN] = 1;
        Wt[NN] = x;
        LP[NN] = RP[NN] = x;
        cl[NN] = 1;
        pri[NN] = rnd();
    }
    for (ll x = 1; x <= n; x++) ans += x * x;

    for (int i = 0; i < q; i++) {
        Trip key;
        key.a = oa[i]; key.b = ob[i]; key.y = oy[i];
        int lo = 0, hi = P - 1;
        while (lo < hi) {
            int mid = (lo + hi) >> 1;
            if (cmp_trip(&uniq[mid], &key) < 0) lo = mid + 1; else hi = mid;
        }
        int p = lo;
        int a = oa[i], b = ob[i];
        int ka = keyidx[2 * i], kb = keyidx[2 * i + 1];

        if (oc[i] == '+') {
            for (int j = 0; j < 4; j++) {
                ++NN;
                sz[NN] = 1;
                pri[NN] = rnd();
                ids[p][j] = NN;
            }
            int Ba = ids[p][0], Aa = ids[p][1], Bb = ids[p][2], Ab = ids[p][3];

            int La, Ua, Lb, Ub;
            get_lu(a, ka, &La, &Ua);
            get_lu(b, kb, &Lb, &Ub);

            if (La == Ua) open_it(root_of(La)); else cut_edge(La, Ua);
            if (Lb == Ub) open_it(root_of(Lb)); else cut_edge(Lb, Ub);

            bit_add(ka, 1); epB[ka] = Ba; epA[ka] = Aa;
            bit_add(kb, 1); epB[kb] = Bb; epA[kb] = Ab;

            int m1 = merge_(Ba, Ab);
            int m2 = merge_(Bb, Aa);
            join_paths(La, Ub, m1);
            join_paths(Lb, Ua, m2);
        } else {
            int Ba = ids[p][0], Aa = ids[p][1], Bb = ids[p][2], Ab = ids[p][3];

            bit_add(ka, -1);
            bit_add(kb, -1);

            int La, Ua, Lb, Ub;
            get_lu(a, ka, &La, &Ua);
            get_lu(b, kb, &Lb, &Ub);

            cut_edge(La, Ba); cut_edge(Ab, Ub);
            cut_edge(Lb, Bb); cut_edge(Aa, Ua);

            join_paths(La, Ua, 0);
            join_paths(Lb, Ub, 0);
        }
        printf("%lld\n", ans);
    }
    return 0;
}
