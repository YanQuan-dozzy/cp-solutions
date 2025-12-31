#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct SegTree {
    int n;
    vector<ll> mn, lazy;
    SegTree(const vector<ll>& a) {
        n = (int)a.size();
        mn.assign(4 * n + 4, 0);
        lazy.assign(4 * n + 4, 0);
        build(1, 0, n - 1, a);
    }
    void build(int o, int l, int r, const vector<ll>& a) {
        if (l == r) { mn[o] = a[l]; return; }
        int m = (l + r) >> 1;
        build(o << 1, l, m, a);
        build(o << 1 | 1, m + 1, r, a);
        mn[o] = min(mn[o << 1], mn[o << 1 | 1]);
    }
    void apply(int o, ll v) { mn[o] += v; lazy[o] += v; }
    void push(int o) {
        if (lazy[o]) { apply(o << 1, lazy[o]); apply(o << 1 | 1, lazy[o]); lazy[o] = 0; }
    }
    void upd(int o, int l, int r, int ql, int qr, ll v) {
        if (ql <= l && r <= qr) { apply(o, v); return; }
        push(o);
        int m = (l + r) >> 1;
        if (ql <= m) upd(o << 1, l, m, ql, qr, v);
        if (qr > m) upd(o << 1 | 1, m + 1, r, ql, qr, v);
        mn[o] = min(mn[o << 1], mn[o << 1 | 1]);
    }
    ll qry(int o, int l, int r, int ql, int qr) {
        if (ql <= l && r <= qr) return mn[o];
        push(o);
        int m = (l + r) >> 1;
        ll res = LLONG_MAX;
        if (ql <= m) res = min(res, qry(o << 1, l, m, ql, qr));
        if (qr > m) res = min(res, qry(o << 1 | 1, m + 1, r, ql, qr));
        return res;
    }
};

int main() {
    int n, q;
    if (scanf("%d %d", &n, &q) != 2) return 0;
    int m = n - 1;
    vector<ll> c(m);
    for (int i = 0; i < m; ++i) scanf("%lld", &c[i]);
    vector<pair<int,int>> ord(q);
    for (int i = 0; i < q; ++i) {
        int s, t;
        scanf("%d %d", &s, &t);
        if (s > t) swap(s, t);
        ord[i] = {s, t};
    }
    sort(ord.begin(), ord.end(), [](const pair<int,int>& a, const pair<int,int>& b) {
        if (a.second != b.second) return a.second < b.second;
        return a.first < b.first;
    });

    SegTree seg(c);
    ll ans = 0;
    for (auto& o : ord) {
        int l = o.first, r = o.second - 1; // 边区间 [l, r]
        ll d = seg.qry(1, 0, m - 1, l, r);
        if (d > 0) {
            ans += d;
            seg.upd(1, 0, m - 1, l, r, -d);
        }
    }
    printf("%lld\n", ans);
    return 0;
}
