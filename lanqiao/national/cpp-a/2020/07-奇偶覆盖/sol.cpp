// 蓝桥杯 2020 国赛 C/C++ A 组 · G · 奇偶覆盖
// 做法：扫描线按 x 排序矩形左右边界；线段树维护每个 y 区间被覆盖 0/1/>=2 次的长度，
//       横向条带面积 = 条带宽 × 对应长度，分别累计奇数层与偶数(>=2)层面积
// 复杂度：O(n log n)
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int n, m;
vector<ll> ys;

struct Ev { ll x; int l, r, d; };
vector<Ev> ev;

struct Node {
    int cov;
    ll r0, r1, r2;   // 不含本节点 cov 时，子孙覆盖层数 0/1/>=2 的长度
    ll c0, c1, c2;   // 叠加本节点 cov 后的实际分类长度
};
vector<Node> tr;

static inline void classify(ll len, int act, ll& o0, ll& o1, ll& o2) {
    if (act == 0) o0 += len;
    else if (act == 1) o1 += len;
    else o2 += len;
}

void recalc(int p) {
    int c = tr[p].cov;
    ll o0 = 0, o1 = 0, o2 = 0;
    classify(tr[p].r0, c, o0, o1, o2);
    classify(tr[p].r1, c + 1, o0, o1, o2);
    classify(tr[p].r2, c + 2, o0, o1, o2);
    tr[p].c0 = o0; tr[p].c1 = o1; tr[p].c2 = o2;
}

void pushup(int p) {
    tr[p].r0 = tr[p << 1].c0 + tr[p << 1 | 1].c0;
    tr[p].r1 = tr[p << 1].c1 + tr[p << 1 | 1].c1;
    tr[p].r2 = tr[p << 1].c2 + tr[p << 1 | 1].c2;
    recalc(p);
}

void build(int p, int l, int r) {
    tr[p].cov = 0;
    if (l + 1 == r) {
        tr[p].r0 = ys[r] - ys[l]; tr[p].r1 = tr[p].r2 = 0;
        recalc(p); return;
    }
    int mid = (l + r) / 2;
    build(p << 1, l, mid);
    build(p << 1 | 1, mid, r);
    pushup(p);
}

void update(int p, int l, int r, int ql, int qr, int d) {
    if (ql <= l && r <= qr) { tr[p].cov += d; recalc(p); return; }
    int mid = (l + r) / 2;
    if (ql < mid) update(p << 1, l, mid, ql, qr, d);
    if (qr > mid) update(p << 1 | 1, mid, r, ql, qr, d);
    pushup(p);
}

int main() {
    ios::sync_with_stdio(false);
    cin >> n;
    vector<array<ll, 4>> rc(n);
    for (auto& z : rc) {
        cin >> z[0] >> z[1] >> z[2] >> z[3];
        ys.push_back(z[1]); ys.push_back(z[3]);
    }
    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());
    m = (int)ys.size();
    for (auto& z : rc) {
        int l = lower_bound(ys.begin(), ys.end(), z[1]) - ys.begin();
        int r = lower_bound(ys.begin(), ys.end(), z[3]) - ys.begin();
        ev.push_back({z[0], l, r, 1});
        ev.push_back({z[2], l, r, -1});
    }
    sort(ev.begin(), ev.end(), [](const Ev& a, const Ev& b) { return a.x < b.x; });
    tr.assign(4 * m + 5, {0, 0, 0, 0, 0, 0});
    build(1, 0, m);

    ll odd = 0, even = 0, prevx = ev[0].x;
    for (int i = 0; i < (int)ev.size(); ) {
        ll x = ev[i].x;
        odd += (x - prevx) * tr[1].c1;
        even += (x - prevx) * tr[1].c2;
        while (i < (int)ev.size() && ev[i].x == x) {
            update(1, 0, m, ev[i].l, ev[i].r, ev[i].d);
            ++i;
        }
        prevx = x;
    }
    cout << odd << "\n" << even << "\n";
    return 0;
}
