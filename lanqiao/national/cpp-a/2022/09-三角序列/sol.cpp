// 蓝桥杯 2022 国赛 C/C++ A 组 · I · 三角序列（题号 2182，洛谷 P8797）
// 题意：n 个三角形（边长 a_i、方向 d_i），m 次询问区间 [l,r] 内至少 v 个点所需的最小高度 h。
// 做法：二分高度 h。边界三角形等差数列单算；中间完整三角形用小波树维护区间内
//       边长 ≤h 的个数、边长和、总点数，>h 组由整区间前缀汇总减去。
// 常数优化：整文件 fread 指针解析、输出缓冲一次写出、小波树单路下降。
#include <bits/stdc++.h>
using namespace std;
#pragma GCC optimize("O3,unroll-loops")
typedef long long ll;
const int N = 200010;

int n, m;
ll pos[N];
int a[N], d[N], hh[N], rk[N];
int n_, maxA;
ll pc[N], ps[N], pt[N];

// ---------- 快读 / 输出 ----------
static char ibuf[13 << 20];
static int ilen = 0, ip = 0;
static int readAll() {
    int n0 = 0;
    while (n0 < (int)sizeof(ibuf)) {
        int r = (int)fread(ibuf + n0, 1, sizeof(ibuf) - n0, stdin);
        if (r <= 0) break;
        n0 += r;
    }
    ilen = n0; return n0;
}
inline ll nxt() {
    while (ip < ilen && (ibuf[ip] < '0' || ibuf[ip] > '9')) ++ip;
    ll x = 0;
    while (ip < ilen && ibuf[ip] >= '0' && ibuf[ip] <= '9') { x = x * 10 + (ibuf[ip] ^ 48); ++ip; }
    return x;
}
static char obuf[2 << 20];
static int op = 0;
inline void wll(ll x) {
    if (x < 0) { obuf[op++] = '-'; x = -x; }
    char tmp[24]; int k = 0;
    if (x == 0) tmp[k++] = '0';
    while (x) { tmp[k++] = char('0' + x % 10); x /= 10; }
    while (k) obuf[op++] = tmp[--k];
    obuf[op++] = '\n';
}

inline ll cal(int id, ll l, ll r, int h_) {
    ll mid, cut, ans = 0;
    if (!d[id]) {
        mid = pos[id] + h_ - 1;
        if (mid >= l) { cut = min(r, mid); ans += 1LL * ((l - pos[id] + 1) + (cut - pos[id] + 1)) * (cut - l + 1) / 2; }
        if (mid < r) { cut = max(l - 1, mid); ans += 1LL * (r - cut) * h_; }
    } else {
        mid = pos[id + 1] - h_;
        if (mid <= r) { cut = max(l, mid); ans += 1LL * ((pos[id + 1] - r) + (pos[id + 1] - cut)) * (r - cut + 1) / 2; }
        if (mid > l) { cut = min(r + 1, mid); ans += 1LL * (cut - l) * h_; }
    }
    return ans;
}

// ---------- 小波树 ----------
struct Node {
    int lo, hi;
    vector<int> z;      // 前缀左子(0)计数
    vector<ll> sa, st; // 前缀边长和、总点数
    Node *lc = nullptr, *rc = nullptr;
};

struct Elem { int rk; ll a, t; };

Node* build(const vector<Elem>& seq, int lo, int hi) {
    Node* nd = new Node();
    nd->lo = lo; nd->hi = hi;
    int len = (int)seq.size();
    nd->z.resize(len + 1, 0);
    nd->sa.resize(len + 1, 0);
    nd->st.resize(len + 1, 0);
    if (len == 0) return nd;
    if (lo == hi) {
        for (int i = 0; i < len; ++i) {
            nd->z[i + 1] = i + 1;
            nd->sa[i + 1] = nd->sa[i] + seq[i].a;
            nd->st[i + 1] = nd->st[i] + seq[i].t;
        }
        return nd;
    }
    int mid = (lo + hi) >> 1;
    vector<Elem> L, R;
    for (int i = 0; i < len; ++i) {
        const Elem& e = seq[i];
        nd->z[i + 1] = nd->z[i] + (e.rk <= mid ? 1 : 0);
        nd->sa[i + 1] = nd->sa[i] + e.a;
        nd->st[i + 1] = nd->st[i] + e.t;
        if (e.rk <= mid) L.push_back(e); else R.push_back(e);
    }
    nd->lc = build(L, lo, mid);
    nd->rc = build(R, mid + 1, hi);
    return nd;
}

void query(Node* nd, int l, int r, int hv, int &G, ll &A, ll &U) {
    if (l > r || !nd) return;
    if (nd->hi <= hv) {
        G += r - l + 1;
        A += nd->sa[r] - nd->sa[l - 1];
        U += nd->st[r] - nd->st[l - 1];
        return;
    }
    if (nd->lo > hv) return;
    int mid = (nd->lo + nd->hi) >> 1;
    int l0 = nd->z[l - 1] + 1, r0 = nd->z[r];
    int l1 = (l - 1) - nd->z[l - 1] + 1, r1 = r - nd->z[r];
    if (hv <= mid) {
        query(nd->lc, l0, r0, hv, G, A, U);
    } else {
        // 左子树整组满足阈值，直接累加其聚合量，只继续递归右路
        if (nd->lc && r0 >= l0) {
            G += r0 - l0 + 1;
            A += nd->lc->sa[r0] - nd->lc->sa[l0 - 1];
            U += nd->lc->st[r0] - nd->lc->st[l0 - 1];
        }
        query(nd->rc, l1, r1, hv, G, A, U);
    }
}

int main() {
    readAll();
    n = (int)nxt(); m = (int)nxt();
    pos[0] = 0; pos[1] = 1;
    for (int i = 1; i <= n; ++i) {
        a[i] = (int)nxt(); d[i] = (int)nxt();
        pos[i + 1] = pos[i] + a[i];
    }
    for (int i = 1; i <= n; ++i) {
        pc[i] = pc[i - 1] + 1;
        ps[i] = ps[i - 1] + a[i];
        pt[i] = pt[i - 1] + 1LL * a[i] * (a[i] + 1) / 2;
    }

    memcpy(hh + 1, a + 1, sizeof(int) * n);
    sort(hh + 1, hh + n + 1);
    n_ = unique(hh + 1, hh + n + 1) - hh - 1;
    vector<Elem> seq;
    seq.reserve(n);
    for (int i = 1; i <= n; ++i) {
        rk[i] = (int)(lower_bound(hh + 1, hh + n_ + 1, a[i]) - hh);
        seq.push_back({ rk[i], a[i], 1LL * a[i] * (a[i] + 1) / 2 });
    }
    maxA = hh[n_];
    Node* root = build(seq, 1, n_);

    vector<int> verOf(maxA + 1);
    {
        int p = 1;
        for (int h_ = 1; h_ <= maxA; ++h_) {
            while (p <= n_ && hh[p] <= h_) ++p;
            verOf[h_] = p - 1;
        }
    }

    ll l1, r1, v, l2, r2, lo, hi, mid;
    for (int i = 1; i <= m; ++i) {
        ll ans = -1;
        l1 = nxt(); r1 = nxt(); v = nxt();
        l2 = upper_bound(pos + 1, pos + n + 2, l1) - pos - 1;
        r2 = upper_bound(pos + 1, pos + n + 2, r1) - pos - 1;
        ll leftEnd = pos[l2 + 1] - 1;
        ll rightStart = pos[r2];

        lo = 1; hi = maxA + 1;
        while (lo <= hi) {
            mid = (lo + hi) >> 1;
            ll tmp = 0;
            if (l2 == r2) {
                tmp = cal((int)l2, l1, r1, (int)mid);
            } else {
                if (r2 > l2 + 1) {
                    int ql = (int)l2 + 1, qr = (int)r2 - 1;
                    int id = (mid > maxA) ? n_ : verOf[(int)mid];
                    int G = 0; ll A = 0, U = 0;
                    query(root, ql, qr, id, G, A, U);
                    ll Ctot = pc[qr] - pc[ql - 1];
                    ll Stot = ps[qr] - ps[ql - 1];
                    ll c2 = Ctot - G, u2 = Stot - A;
                    tmp += U + u2 * mid + 1LL * c2 * (mid - mid * mid) / 2;
                }
                tmp += cal((int)l2, l1, leftEnd, (int)mid);
                tmp += cal((int)r2, rightStart, r1, (int)mid);
            }
            if (tmp >= v) { ans = mid; hi = mid - 1; }
            else lo = mid + 1;
        }
        wll(ans);
    }
    fwrite(obuf, 1, op, stdout);
    return 0;
}
