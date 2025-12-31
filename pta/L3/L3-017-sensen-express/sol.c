#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef long long ll;

#define MAXM 100005

static ll mn[4 * MAXM], lazy[4 * MAXM];
static ll cap[MAXM];

typedef struct { int l, r; } Seg;

static int cmp_seg(const void *a, const void *b) {
    const Seg *x = (const Seg *)a, *y = (const Seg *)b;
    if (x->r != y->r) return x->r < y->r ? -1 : 1;
    if (x->l != y->l) return x->l < y->l ? -1 : 1;
    return 0;
}

static void build(int o, int l, int r) {
    if (l == r) { mn[o] = cap[l]; return; }
    int m = (l + r) >> 1;
    build(o << 1, l, m);
    build(o << 1 | 1, m + 1, r);
    mn[o] = mn[o << 1] < mn[o << 1 | 1] ? mn[o << 1] : mn[o << 1 | 1];
}

static void apply(int o, ll v) { mn[o] += v; lazy[o] += v; }

static void push(int o) {
    if (lazy[o]) {
        apply(o << 1, lazy[o]);
        apply(o << 1 | 1, lazy[o]);
        lazy[o] = 0;
    }
}

static void upd(int o, int l, int r, int ql, int qr, ll v) {
    if (ql <= l && r <= qr) { apply(o, v); return; }
    push(o);
    int m = (l + r) >> 1;
    if (ql <= m) upd(o << 1, l, m, ql, qr, v);
    if (qr > m) upd(o << 1 | 1, m + 1, r, ql, qr, v);
    mn[o] = mn[o << 1] < mn[o << 1 | 1] ? mn[o << 1] : mn[o << 1 | 1];
}

static ll qry(int o, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return mn[o];
    push(o);
    int m = (l + r) >> 1;
    ll res = (ll)4e18;
    if (ql <= m) {
        ll v = qry(o << 1, l, m, ql, qr);
        if (v < res) res = v;
    }
    if (qr > m) {
        ll v = qry(o << 1 | 1, m + 1, r, ql, qr);
        if (v < res) res = v;
    }
    return res;
}

int main(void) {
    int n, q;
    if (scanf("%d %d", &n, &q) != 2) return 0;
    int m = n - 1;
    for (int i = 0; i < m; ++i) scanf("%lld", &cap[i]);

    Seg *ord = (Seg *)malloc(sizeof(Seg) * (size_t)q);
    for (int i = 0; i < q; ++i) {
        int s, t;
        scanf("%d %d", &s, &t);
        if (s > t) { int tmp = s; s = t; t = tmp; }
        ord[i].l = s;
        ord[i].r = t;
    }
    qsort(ord, (size_t)q, sizeof(Seg), cmp_seg);

    build(1, 0, m - 1);
    ll ans = 0;
    for (int i = 0; i < q; ++i) {
        int l = ord[i].l, r = ord[i].r - 1;
        ll d = qry(1, 0, m - 1, l, r);
        if (d > 0) {
            ans += d;
            upd(1, 0, m - 1, l, r, -d);
        }
    }
    printf("%lld\n", ans);
    free(ord);
    return 0;
}
