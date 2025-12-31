// 蓝桥杯 2021 省赛 B 组 I · 双向排序
//
// 题意：初始序列 1..n，m 次操作：
//   p=0：把 a[1..q] 降序；p=1：把 a[q..n] 升序。求最终序列。
// 做法：任何时刻序列都是「左边降序 + 右边升序」的 V 形（排序区间只会把一段并入左/右半边）。
//   于是只需关心每个「值」落在左半边（D）还是右半边（A）：
//     - 前缀 q 降序且 q > 当前左半边长度 v：把值最小的 q-v 个 A 值改成 D；
//     - 后缀 q 升序且 q <= v：把值最小的 v-q+1 个 D 值改成 A。
//   「把最小的 k 个某类值改标签」等价于「把标签为某类、且位置 ≤ 第 k 个该类值的位置的前缀整体赋成该类」，
//   因此用一棵支持「区间赋值 + 第 k 个某类值查询」的线段树即可。最后按标签输出：
//   D 值降序在前，A 值升序在后。
// 复杂度：O((n + m) log n)
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;

int n, m;
int cntD[MAXN << 2];      // 区间内 D 的个数
int lazy[MAXN << 2];      // -1: 无标记，0: 全 A，1: 全 D

void applyTag(int t, int l, int r, int v) {
    cntD[t] = v ? (r - l + 1) : 0;
    lazy[t] = v;
}

void pushDown(int t, int l, int r) {
    if (lazy[t] == -1 || l == r) return;
    int mid = (l + r) >> 1;
    applyTag(t << 1, l, mid, lazy[t]);
    applyTag(t << 1 | 1, mid + 1, r, lazy[t]);
    lazy[t] = -1;
}

void assignRange(int t, int l, int r, int ql, int qr, int v) {
    if (ql <= l && r <= qr) { applyTag(t, l, r, v); return; }
    pushDown(t, l, r);
    int mid = (l + r) >> 1;
    if (ql <= mid) assignRange(t << 1, l, mid, ql, qr, v);
    if (qr > mid) assignRange(t << 1 | 1, mid + 1, r, ql, qr, v);
    cntD[t] = cntD[t << 1] + cntD[t << 1 | 1];
}

// 找最小的位置 p，使 1..p 内「type 类」的个数 >= k（type=1 查 D，type=0 查 A）
int kthPos(int t, int l, int r, int k, int type) {
    if (l == r) return l;
    pushDown(t, l, r);
    int mid = (l + r) >> 1;
    int leftLen = mid - l + 1;
    int leftCnt = type ? cntD[t << 1] : leftLen - cntD[t << 1];
    if (k <= leftCnt) return kthPos(t << 1, l, mid, k, type);
    return kthPos(t << 1 | 1, mid + 1, r, k - leftCnt, type);
}

void collect(int t, int l, int r, vector<char>& lab) {
    if (l == r) { lab[l] = (char)cntD[t]; return; }
    pushDown(t, l, r);
    int mid = (l + r) >> 1;
    collect(t << 1, l, mid, lab);
    collect(t << 1 | 1, mid + 1, r, lab);
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;

    for (int i = 0; i < m; ++i) {
        int p, q;
        scanf("%d %d", &p, &q);
        int v = cntD[1];                       // 当前左半边长度
        if (p == 0) {
            if (q > v) {
                int k = q - v;
                int pos = kthPos(1, 1, n, k, 0);   // 第 k 个 A 值的位置
                assignRange(1, 1, n, 1, pos, 1);
            }
        } else {
            if (q <= v) {
                int k = v - q + 1;
                int pos = kthPos(1, 1, n, k, 1);   // 第 k 个 D 值的位置
                assignRange(1, 1, n, 1, pos, 0);
            }
        }
    }

    vector<char> lab(n + 1, 0);
    collect(1, 1, n, lab);

    vector<int> out;
    out.reserve(n);
    for (int x = n; x >= 1; --x) if (lab[x]) out.push_back(x);   // 左半边：降序
    for (int x = 1; x <= n; ++x) if (!lab[x]) out.push_back(x);  // 右半边：升序
    for (int i = 0; i < n; ++i) printf("%d%c", out[i], i + 1 == n ? '\n' : ' ');
    return 0;
}
