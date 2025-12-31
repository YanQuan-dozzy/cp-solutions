// L3-036 血染钟楼 —— O((n+m) log n)
// 与 Rust 优化版逐段对应：
//   * rmin / lmax 用并查集「下一个未赋值位置」按端点序填，O((n+m)α)
//   * pre[x] 同样用并查集向左合并（覆盖随 x 单调增，每格只写一次）
//   * cond_a 自底向上迭代线段树；cond_b 吉司机线段树；两者同一个倒序循环
//   * Case 1：D_i = { p : lmax[p] <= i <= rmin[p] }，差分计数 + 树状数组取第 k 个
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <climits>
#include <vector>
#include <algorithm>

using namespace std;

static const unsigned long long MODV = 998244353ULL;

// ---------------- 快读 ----------------
static char *ibuf;
static size_t ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = fread(ibuf, 1, 1 << 20, stdin);
        ipos = 0;
        if (ilen == 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline int readInt() {
    int c = gc();
    while (c <= ' ') { if (c == -1) return 0; c = gc(); }
    int x = 0;
    while (c > ' ') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

// ---------------- 并查集 ----------------
struct Dsu {
    vector<int> p;
    explicit Dsu(int n) : p(n + 1) { for (int i = 0; i <= n; ++i) p[i] = i; }
    inline int find(int x) {
        int r = x;
        while (p[r] != r) r = p[r];
        while (p[x] != r) { int nx = p[x]; p[x] = r; x = nx; }
        return r;
    }
};

// ---------------- 树状数组（存在性 + 第 k 个） ----------------
struct Bit {
    vector<int> t;
    int n;
    explicit Bit(int n) : t(n + 1, 0), n(n) {}
    inline void add(int i, int v) {
        for (; i <= n; i += i & -i) t[i] += v;
    }
    int kth(int k) const {
        int step = 1;
        while ((step << 1) <= n) step <<= 1;
        int idx = 0;
        for (; step; step >>= 1)
            if (idx + step <= n && t[idx + step] < k) { idx += step; k -= t[idx]; }
        return idx + 1;
    }
};

// ---------------- 吉司机线段树：区间 chmin + 区间 max ----------------
// 紧凑布局：2*2^k 个节点，mx / second_max 分两个数组
struct Beats {
    vector<int> mx, se;
    int sz;
    Beats(int n, int inf) {
        sz = 1;
        while (sz < n) sz <<= 1;
        mx.assign((size_t)sz << 1, inf);
        se.assign((size_t)sz << 1, -1);
    }
    inline void pull(int u) {
        int l = u << 1, r = l | 1;
        int lmx = mx[l], rmx = mx[r];
        mx[u] = lmx > rmx ? lmx : rmx;
        int s;
        if (lmx > rmx)      s = se[l] > rmx ? se[l] : rmx;
        else if (rmx > lmx) s = se[r] > lmx ? se[r] : lmx;
        else                s = se[l] > se[r] ? se[l] : se[r];
        se[u] = s;
    }
    void chmin(int u, int l, int r, int ql, int qr, int v) {
        int m0 = mx[u];
        if (qr < l || r < ql || v >= m0) return;
        if (ql <= l && r <= qr && v > se[u]) { mx[u] = v; return; }
        int lc = u << 1, rc = lc | 1;
        if (mx[lc] > m0) mx[lc] = m0;      // 下传：子节点 max 被父节点 max 封顶
        if (mx[rc] > m0) mx[rc] = m0;
        int m = (l + r) >> 1;
        chmin(lc, l, m, ql, qr, v);
        chmin(rc, m + 1, r, ql, qr, v);
        pull(u);
    }
    int qmax(int u, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return -1;
        int m0 = mx[u];
        if (ql <= l && r <= qr) return m0;
        int lc = u << 1, rc = lc | 1;
        if (mx[lc] > m0) mx[lc] = m0;
        if (mx[rc] > m0) mx[rc] = m0;
        int m = (l + r) >> 1;
        int a = qmax(lc, l, m, ql, qr);
        int b = qmax(rc, m + 1, r, ql, qr);
        return a > b ? a : b;
    }
};

// ---------------- CSR 桶 ----------------
struct Ctx {
    int n;
    vector<int> ls, rs;
    vector<int> hl, nl;   // 按左端点
    vector<int> hr, nr;   // 按右端点
};

static Ctx make_ctx(int n, const vector<int> &ls, const vector<int> &rs) {
    int m = (int)ls.size();
    Ctx cx;
    cx.n = n;
    cx.ls = ls;
    cx.rs = rs;
    cx.hl.assign(n + 2, -1);
    cx.nl.assign(m, -1);
    cx.hr.assign(n + 2, -1);
    cx.nr.assign(m, -1);
    for (int i = 0; i < m; ++i) {
        cx.nl[i] = cx.hl[ls[i]];
        cx.hl[ls[i]] = i;
        cx.nr[i] = cx.hr[rs[i]];
        cx.hr[rs[i]] = i;
    }
    return cx;
}

// 含 p 的区间的最小右端点（按 r 升序填未赋值位置）
static vector<int> compute_rmin(const Ctx &cx) {
    int n = cx.n, inf = n + 1;
    vector<int> rmin(n + 2, inf);
    Dsu dsu(n + 1);
    for (int r = 1; r <= n; ++r) {
        for (int j = cx.hr[r]; j >= 0; j = cx.nr[j]) {
            int l = cx.ls[j];
            int p = dsu.find(l);
            while (p <= r) {
                rmin[p] = r;
                int q = dsu.find(p + 1);
                dsu.p[p] = q;
                p = q;
            }
        }
    }
    return rmin;
}

// 含 p 的区间的最大左端点（按 l 降序填未赋值位置）
static vector<int> compute_lmax(const Ctx &cx) {
    int n = cx.n;
    vector<int> lmax(n + 2, 0);
    Dsu dsu(n + 1);
    for (int l = n; l >= 1; --l) {
        for (int j = cx.hl[l]; j >= 0; j = cx.nl[j]) {
            int r = cx.rs[j];
            int p = dsu.find(l);
            while (p <= r) {
                lmax[p] = l;
                int q = dsu.find(p + 1);
                dsu.p[p] = q;
                p = q;
            }
        }
    }
    return lmax;
}

// ylim[x]：仅当 y >= ylim[x] 时 (x,y) 才可能在 Case 2 中唯一
static vector<int> compute_ylim(const Ctx &cx, const vector<int> &rmin) {
    int n = cx.n, inf = n + 1;
    const vector<int> &ls = cx.ls, &rs = cx.rs;
    const vector<int> &hl = cx.hl, &nl = cx.nl, &hr = cx.hr, &nr = cx.nr;

    // 1) pre[x]：不被 r < x 的区间覆盖的最右位置
    vector<int> pre(n + 2, 0);
    {
        Dsu dsu(n);
        for (int x = 1; x <= n; ++x) {
            for (int j = hr[x - 1]; j >= 0; j = nr[j]) {
                int l = ls[j];
                int p = dsu.find(rs[j]);
                while (p >= l) {
                    int q = dsu.find(p - 1);
                    dsu.p[p] = q;
                    p = q;
                }
            }
            pre[x] = (x >= 2) ? dsu.find(x - 1) : 0;
        }
    }

    // 2) cond_a（迭代线段树，单点 chmin + 区间 min）与 cond_b（吉司机）合并扫描
    vector<int> cond_a(n + 2, inf), cond_b(n + 2, 1);
    {
        int sz = 1;
        while (sz < n) sz <<= 1;
        vector<int> tree((size_t)sz << 1, INT_MAX);
        Beats bt(n, inf);
        int bsz = bt.sz;

        for (int x = n; x >= 1; --x) {
            // cond_a：加入右端点恰为 x 的区间
            for (int j = hr[x]; j >= 0; j = nr[j]) {
                int i = sz + ls[j] - 1;
                int v = rs[j];
                if (v < tree[i]) {
                    tree[i] = v;
                    i >>= 1;
                    while (i > 0) {
                        int nv = tree[i << 1] < tree[i << 1 | 1] ? tree[i << 1] : tree[i << 1 | 1];
                        if (tree[i] == nv) break;
                        tree[i] = nv;
                        i >>= 1;
                    }
                }
            }
            // cond_b：加入左端点恰为 x+1 的区间
            if (x + 1 <= n) {
                for (int j = hl[x + 1]; j >= 0; j = nl[j])
                    bt.chmin(1, 1, bsz, ls[j], rs[j], rs[j]);
            }

            if (rmin[x] == inf) continue;

            int p = pre[x];
            if (p < x) {
                int lo = p + sz, hi = x + sz;          // [p+1, x]
                int res = INT_MAX;
                while (lo < hi) {
                    if (lo & 1) { if (tree[lo] < res) res = tree[lo]; ++lo; }
                    if (hi & 1) { --hi; if (tree[hi] < res) res = tree[hi]; }
                    lo >>= 1; hi >>= 1;
                }
                if (res != INT_MAX) cond_a[x] = res + 1;
            }
            if (rmin[x] == x) {
                cond_b[x] = 1;
            } else {
                int v = bt.qmax(1, 1, bsz, x + 1, rmin[x]);
                cond_b[x] = (v >= inf) ? inf : v + 1;
            }
        }
    }

    vector<int> ylim(n + 2, inf);
    for (int x = 1; x <= n; ++x) {
        if (rmin[x] == inf) continue;
        int v = x + 1;
        if (cond_a[x] > v) v = cond_a[x];
        if (cond_b[x] > v) v = cond_b[x];
        ylim[x] = (v > n) ? inf : v;
    }
    return ylim;
}

int main() {
    ibuf = (char *)malloc(1 << 20);
    int t = readInt();

    vector<int> ls, rs, ls2, rs2, rmin2, xlim;
    vector<unsigned long long> c1;

    for (int tc = 0; tc < t; ++tc) {
        int n = readInt(), m = readInt();
        ls.assign(m, 0);
        rs.assign(m, 0);
        for (int i = 0; i < m; ++i) { ls[i] = readInt(); rs[i] = readInt(); }

        Ctx cx = make_ctx(n, ls, rs);
        vector<int> rmin = compute_rmin(cx);
        vector<int> lmax = compute_lmax(cx);
        vector<int> ylim = compute_ylim(cx, rmin);

        // 镜像求 xlim
        ls2.assign(m, 0);
        rs2.assign(m, 0);
        for (int i = 0; i < m; ++i) { ls2[i] = n + 1 - rs[i]; rs2[i] = n + 1 - ls[i]; }
        Ctx cx2 = make_ctx(n, ls2, rs2);
        // 镜像后的 rmin' 由原问题的 lmax 变换得到：rmin'[n+1-y] = n+1-lmax[y]
        rmin2.assign(n + 2, n + 1);
        for (int y = 1; y <= n; ++y)
            if (lmax[y] > 0) rmin2[n + 1 - y] = n + 1 - lmax[y];
        vector<int> ylim2 = compute_ylim(cx2, rmin2);
        xlim.assign(n + 2, 0);
        for (int y = 1; y <= n; ++y) {
            int v = ylim2[n + 1 - y];
            xlim[y] = (v > n) ? 0 : n + 1 - v;
        }

        // Case 1：D_i = { p : lmax[p] <= i <= rmin[p] }，恰有 2 个位置即为一对
        c1.clear();
        {
            vector<int> diff(n + 2, 0);
            vector<int> addHead(n + 2, -1), addNxt(n + 1, -1);
            vector<int> remHead(n + 2, -1), remNxt(n + 1, -1);
            for (int p = 1; p <= n; ++p) {
                int lo = lmax[p] > 1 ? lmax[p] : 1;
                int hi = rmin[p] < n ? rmin[p] : n;
                if (lo <= hi) {
                    ++diff[lo];
                    --diff[hi + 1];
                    addNxt[p] = addHead[lo];
                    addHead[lo] = p;
                    remNxt[p] = remHead[hi + 1];
                    remHead[hi + 1] = p;
                }
            }
            Bit bit(n);
            int cur = 0;
            for (int i = 1; i <= n; ++i) {
                cur += diff[i];
                for (int p = remHead[i]; p >= 0; p = remNxt[p]) bit.add(p, -1);
                for (int p = addHead[i]; p >= 0; p = addNxt[p]) bit.add(p, 1);
                if (cur == 2) {
                    int a = bit.kth(1), b = bit.kth(2);
                    if (a > b) { int tmp = a; a = b; b = tmp; }
                    c1.push_back(((unsigned long long)a << 20) | (unsigned)b);
                }
            }
            sort(c1.begin(), c1.end());
            c1.erase(unique(c1.begin(), c1.end()), c1.end());
        }

        // 二维数点：x < y, y >= ylim[x], x <= xlim[y]
        vector<int> cnt(n + 2, 0);
        for (int x = 1; x <= n; ++x)
            if (ylim[x] <= n) ++cnt[ylim[x]];
        vector<int> pos(n + 2, 0);
        int acc = 0;
        for (int v = 1; v <= n; ++v) { pos[v] = acc; acc += cnt[v]; }
        vector<int> order(acc);
        vector<int> fillPos(pos);
        for (int x = 1; x <= n; ++x)
            if (ylim[x] <= n) order[fillPos[ylim[x]]++] = x;

        vector<int> bit(n + 2, 0);
        unsigned long long ans = 0;
        for (int y = 1; y <= n; ++y) {
            for (int k = pos[y]; k < pos[y] + cnt[y]; ++k) {
                for (int i = order[k]; i <= n; i += i & -i) ++bit[i];
            }
            int ub = xlim[y] < y - 1 ? xlim[y] : y - 1;
            for (int i = ub; i > 0; i &= i - 1) ans += (unsigned)bit[i];
        }

        for (size_t k = 0; k < c1.size(); ++k) {
            int a = (int)(c1[k] >> 20);
            int b = (int)(c1[k] & ((1ULL << 20) - 1));
            if (!(b >= ylim[a] && a <= xlim[b])) ++ans;
        }

        printf("%llu\n", ans % MODV);
    }
    return 0;
}
