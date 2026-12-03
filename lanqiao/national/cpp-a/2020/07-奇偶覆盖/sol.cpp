// 蓝桥杯 2020 国赛 C/C++ A 组 · G · 奇偶覆盖（题号 1040，洛谷 P8734）
// 做法：扫描线按 x 排序矩形左右边界；线段树在 y 方向维护两类长度——
//       s1：被奇数个矩形覆盖的长度；s2：被偶数（>=2）个矩形覆盖的长度。
//       横向条带面积 = 条带宽度 × 对应长度，分别累计奇数层与偶数层面积。
// 复杂度：事件 2n 个，每次区间修改 O(log n)，总时间 O(n log n)，空间 O(n)。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int n, m;
vector<ll> ys;

struct Ev { ll x; int l, r, d; };
vector<Ev> ev;

struct Node {
    int l, r;      // 离散化下标区间（半开 [l, r)）
    int cnt;       // 本节点整段被叠加的覆盖层数（懒标记）
    ll s1, s2;     // 奇数层长度、偶数(>=2)层长度
};
vector<Node> tr;

// 由子节点信息 + 本节点 cnt 重算 s1/s2
void pull(int p) {
    int l = tr[p].l, r = tr[p].r;
    ll len = ys[r] - ys[l];
    ll c1 = 0, c2 = 0;
    if (l + 1 < r) {  // 非叶子，取左右子节点的实际分类长度
        c1 = tr[p << 1].s1 + tr[p << 1 | 1].s1;
        c2 = tr[p << 1].s2 + tr[p << 1 | 1].s2;
    }
    if (tr[p].cnt == 0) {
        // 本节点无叠加：分类与子节点一致
        tr[p].s1 = c1;
        tr[p].s2 = c2;
    } else if (tr[p].cnt & 1) {
        // 叠加奇数次：子节点奇数层变偶数层，子节点偶数层与未覆盖层变奇数层
        tr[p].s2 = c1;
        tr[p].s1 = len - tr[p].s2;
    } else {
        // 叠加偶数次（>=2）：奇偶性不变，未覆盖层并入偶数层
        tr[p].s1 = c1;
        tr[p].s2 = len - tr[p].s1;
    }
}

void build(int p, int l, int r) {
    tr[p].l = l; tr[p].r = r;
    tr[p].cnt = 0; tr[p].s1 = tr[p].s2 = 0;
    if (l + 1 == r) return;
    int mid = (l + r) >> 1;
    build(p << 1, l, mid);
    build(p << 1 | 1, mid, r);
}

void update(int p, int ql, int qr, int d) {
    int l = tr[p].l, r = tr[p].r;
    if (ql <= l && r <= qr) {
        tr[p].cnt += d;
        pull(p);
        return;
    }
    int mid = (l + r) >> 1;
    if (ql < mid) update(p << 1, ql, qr, d);
    if (qr > mid) update(p << 1 | 1, ql, qr, d);
    pull(p);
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
        ev.push_back({z[0], l, r, 1});   // 左边界 +1
        ev.push_back({z[2], l, r, -1}); // 右边界 -1
    }
    sort(ev.begin(), ev.end(), [](const Ev& a, const Ev& b) { return a.x < b.x; });

    tr.assign(4 * m + 5, Node());
    build(1, 0, m);

    ll odd = 0, even = 0, prevx = ev[0].x;
    for (int i = 0; i < (int)ev.size(); ) {
        ll x = ev[i].x;
        odd  += (x - prevx) * tr[1].s1;  // 条带内奇数层面积
        even += (x - prevx) * tr[1].s2;  // 条带内偶数(>=2)层面积
        while (i < (int)ev.size() && ev[i].x == x) {
            update(1, ev[i].l, ev[i].r, ev[i].d);
            ++i;
        }
        prevx = x;
    }
    cout << odd << "\n" << even << "\n";
    return 0;
}
