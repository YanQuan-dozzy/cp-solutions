// 蓝桥杯 2022 国赛 C/C++ A 组 · I · 三角序列
// 题意：n 个三角形（边长 a_i、方向 d_i），m 次询问区间 [l,r] 内至少 v 个点所需的最小高度 h。
// 做法：二分高度 h。统计区间内高度 ≤h 的点数：
//       边界三角形按梯形/矩形等差数列单独计算；中间被区间完整包含的三角形，
//       用主席树按边长 a_i 为版本，维护三角形个数、边长和、总点数，分 a_i≤h 与 >h 两类求和。
// 复杂度：O((n+m) log² n)，暴力逐点/逐三角形枚举会超时。
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 200010;

int n, m;
ll pos[N];          // 第 i 个三角形最左列下标
int h[N], d[N], hh[N], ord[N];
int n_;

struct Node {
    int l, r, c;
    ll v1, v2;
} t[N * 20];
int Rt[N], num;

inline ll read() {
    char in = getchar();
    ll x = 0;
    while (!isdigit(in)) in = getchar();
    while (isdigit(in)) { x = x * 10 + (in ^ 48); in = getchar(); }
    return x;
}

inline bool cmp(int a, int b) { return h[a] < h[b]; }

// 第 id 个三角形在列区间 [l,r] 内高度 ≤ h_ 的点数
inline ll cal(int id, ll l, ll r, int h_) {
    ll mid, cut, ans = 0;
    if (!d[id]) {
        // 右靠（左边较低）三角形
        mid = pos[id] + h_ - 1;
        if (mid >= l) {
            cut = min(r, mid);
            ans += 1LL * ((l - pos[id] + 1) + (cut - pos[id] + 1)) * (cut - l + 1) / 2;
        }
        if (mid < r) {
            cut = max(l - 1, mid);
            ans += 1LL * (r - cut) * h_;
        }
    } else {
        // 左靠（右边较低）三角形
        mid = pos[id + 1] - h_;
        if (mid <= r) {
            cut = max(l, mid);
            ans += 1LL * ((pos[id + 1] - r) + (pos[id + 1] - cut)) * (r - cut + 1) / 2;
        }
        if (mid > l) {
            cut = min(r + 1, mid);
            ans += 1LL * (cut - l) * h_;
        }
    }
    return ans;
}

inline void up(int rt) {
    t[rt].c = t[t[rt].l].c + t[t[rt].r].c;
    t[rt].v1 = t[t[rt].l].v1 + t[t[rt].r].v1;
    t[rt].v2 = t[t[rt].l].v2 + t[t[rt].r].v2;
}

inline void upd(int k, int x, int &rt, int L = 1, int R = n) {
    int rt_ = ++num;
    t[rt_] = t[rt];
    rt = rt_;
    if (L == R) {
        t[rt].c += 1;
        t[rt].v1 += x;
        t[rt].v2 += 1LL * (1 + x) * x / 2;
        return;
    }
    int mid = (L + R) >> 1;
    if (k <= mid) upd(k, x, t[rt].l, L, mid);
    else upd(k, x, t[rt].r, mid + 1, R);
    up(rt);
}

typedef pair<int, pair<ll, ll> > Info;

inline Info operator+(const Info &a, const Info &b) {
    return {a.first + b.first, {a.second.first + b.second.first,
                                a.second.second + b.second.second}};
}

inline Info qry(int l, int r, int rt_, int rt, int L = 1, int R = n) {
    if (l <= L && R <= r)
        return {t[rt].c - t[rt_].c, {t[rt].v1 - t[rt_].v1, t[rt].v2 - t[rt_].v2}};
    int mid = (L + R) >> 1;
    if (r <= mid) return qry(l, r, t[rt_].l, t[rt].l, L, mid);
    if (l > mid)  return qry(l, r, t[rt_].r, t[rt].r, mid + 1, R);
    return qry(l, r, t[rt_].l, t[rt].l, L, mid) +
           qry(l, r, t[rt_].r, t[rt].r, mid + 1, R);
}

int main() {
    ll l1, r1, v, l2, r2, l, r, mid;
    n = read(); m = read();
    pos[0] = 1;
    for (int i = 1; i <= n; ++i) {
        pos[i] = pos[i - 1] + h[i - 1];
        h[i] = hh[i] = read();
        d[i] = read();
        ord[i] = i;
    }
    pos[0] = 0;
    pos[n + 1] = pos[n] + h[n];

    sort(hh + 1, hh + n + 1);
    n_ = unique(hh + 1, hh + n + 1) - hh - 1;
    sort(ord + 1, ord + n + 1, cmp);

    int id = 0;
    for (int i = 1; i <= n; ++i) {
        int now = ord[i], pre = ord[i - 1];
        if (h[now] != h[pre]) { ++id; Rt[id] = Rt[id - 1]; }
        upd(now, h[now], Rt[id]);
    }

    ll tmp, ans;
    Info tmp_;
    for (int i = 1; i <= m; ++i) {
        ans = -1;
        l1 = read(); r1 = read(); v = read();
        l2 = upper_bound(pos + 1, pos + n + 2, l1) - pos - 1;
        r2 = upper_bound(pos + 1, pos + n + 2, r1) - pos - 1;

        l = 1; r = hh[n_] + 1;
        while (l <= r) {
            tmp = 0;
            mid = (l + r) >> 1;
            if (l2 == r2) {
                tmp = cal(l2, l1, r1, (int)mid);
            } else {
                if (r2 > l2 + 1) {
                    id = upper_bound(hh + 1, hh + n_ + 1, mid) - hh - 1;
                    tmp_ = qry(l2 + 1, r2 - 1, Rt[id], Rt[n_]);
                    tmp += 1LL * tmp_.second.first * mid;
                    tmp += 1LL * tmp_.first * (mid - mid * mid) / 2;
                    tmp_ = qry(l2 + 1, r2 - 1, Rt[0], Rt[id]);
                    tmp += tmp_.second.second;
                }
                tmp += cal(l2, l1, pos[l2 + 1] - 1, (int)mid);
                tmp += cal(r2, pos[r2], r1, (int)mid);
            }
            if (tmp >= v) { ans = mid; r = mid - 1; }
            else l = mid + 1;
        }
        printf("%lld\n", ans);
    }
    return 0;
}
