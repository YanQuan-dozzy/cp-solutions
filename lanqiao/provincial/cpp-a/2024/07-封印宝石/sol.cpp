// 蓝桥杯 2024 省赛 C/C++ A 组 G · 封印宝石
//
// 题意：宝石 i 可放入盒子 j ≤ i，消耗 i-j 体力，总消耗 ≤ k；每个盒子至多一颗宝石，相邻盒子魔力值不能相同。
// 求字典序最大的盒子序列（空盒记 -1）。
// 做法：贪心从左往右填盒子。因为任何魔力值 > -1，能填就填；第 j 个盒子在「剩余体力 rem」下最多能拿
//   下标 ≤ j+rem 的宝石，取其中魔力值最大且不等于前一盒魔力值的（同值取最小下标，最省体力）；用线段树
//   维护每段下标的「最大、次大不同魔力值」并支持删点，再二分定位最左同值位置。
//   （总消耗只与所选下标集合有关，故「同值取最小下标」不会更差，见 README 的交换论证。）
// 复杂度：O(n log n)。
#include <bits/stdc++.h>
using namespace std;

static char buf[1 << 20];
static int bpos = 0, blen = 0;
static inline int gc() {
    if (bpos == blen) { blen = (int)fread(buf, 1, sizeof(buf), stdin); bpos = 0; if (blen <= 0) return 0; }
    return buf[bpos++];
}
static inline long long readLL() {
    int c = gc(), neg = 0;
    while (c < '0' || c > '9') { if (!c) return 0; if (c == '-') neg = 1; c = gc(); }
    long long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return neg ? -x : x;
}

const int MAXN = 100005;
int n;
long long K;
long long a[MAXN];
long long mx1[MAXN << 2], mx2[MAXN << 2];   // 区间内最大 / 次大（互不相同）的魔力值
long long seq[MAXN];

void pull(int t) {
    long long c[4] = {mx1[t << 1], mx2[t << 1], mx1[t << 1 | 1], mx2[t << 1 | 1]};
    long long b1 = -1, b2 = -1;
    for (long long v : c) {
        if (v > b1) { b2 = b1; b1 = v; }
        else if (v < b1 && v > b2) b2 = v;
    }
    mx1[t] = b1;
    mx2[t] = b2;
}

void build(int t, int l, int r) {
    if (l == r) { mx1[t] = a[l]; mx2[t] = -1; return; }
    int mid = (l + r) >> 1;
    build(t << 1, l, mid);
    build(t << 1 | 1, mid + 1, r);
    pull(t);
}

void upd(int t, int l, int r, int p, long long v) {
    if (l == r) { mx1[t] = v; mx2[t] = -1; return; }
    int mid = (l + r) >> 1;
    if (p <= mid) upd(t << 1, l, mid, p, v);
    else upd(t << 1 | 1, mid + 1, r, p, v);
    pull(t);
}

// 返回区间内（最大, 次大）两个不同的魔力值，没有则为 -1
pair<long long, long long> qry(int t, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return {mx1[t], mx2[t]};
    int mid = (l + r) >> 1;
    pair<long long, long long> res = {-1, -1};
    if (ql <= mid) {
        auto p = qry(t << 1, l, mid, ql, qr);
        long long c[4] = {res.first, res.second, p.first, p.second};
        long long b1 = -1, b2 = -1;
        for (long long v : c) {
            if (v > b1) { b2 = b1; b1 = v; }
            else if (v < b1 && v > b2) b2 = v;
        }
        res = {b1, b2};
    }
    if (qr > mid) {
        auto p = qry(t << 1 | 1, mid + 1, r, ql, qr);
        long long c[4] = {res.first, res.second, p.first, p.second};
        long long b1 = -1, b2 = -1;
        for (long long v : c) {
            if (v > b1) { b2 = b1; b1 = v; }
            else if (v < b1 && v > b2) b2 = v;
        }
        res = {b1, b2};
    }
    return res;
}

// 区间内魔力值恰为 v 的最左下标（保证存在）
int findLeft(int t, int l, int r, int ql, int qr, long long v) {
    if (r < ql || qr < l || mx1[t] < v) return -1;
    if (l == r) return mx1[t] == v ? l : -1;
    int mid = (l + r) >> 1;
    int res = findLeft(t << 1, l, mid, ql, qr, v);
    if (res != -1) return res;
    return findLeft(t << 1 | 1, mid + 1, r, ql, qr, v);
}

int main() {
    n = (int)readLL();
    K = readLL();
    if (!n) return 0;
    for (int i = 1; i <= n; ++i) a[i] = readLL();
    build(1, 1, n);

    long long rem = K;
    long long prev = -1;                    // 上一个（相邻）盒子的魔力值
    for (int j = 1; j <= n; ++j) {
        long long right = (long long)j + rem;
        if (right > n) right = n;
        long long v = -1;
        if (j <= right) {
            auto pr = qry(1, 1, n, j, (int)right);
            if (pr.first > 0 && pr.first != prev) v = pr.first;
            else if (pr.second > 0) v = pr.second;
        }
        if (v <= 0) {                       // 放不了，盒子留空
            seq[j] = -1;
            prev = -1;
            continue;
        }
        int pos = findLeft(1, 1, n, j, (int)right, v);
        rem -= (long long)pos - j;
        upd(1, 1, n, pos, -1);
        seq[j] = v;
        prev = v;
    }
    for (int i = 1; i <= n; ++i) printf("%lld%c", seq[i], " \n"[i == n]);
    return 0;
}
