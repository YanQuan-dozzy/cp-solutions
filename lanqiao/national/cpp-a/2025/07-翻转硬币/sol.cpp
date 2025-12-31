// 蓝桥杯 2025 国赛 C/C++ A 组 · G · 翻转硬币
// 思路：按下标模 6 分成 6 个同余类。
//   步长 2 只翻奇数位 {0,2,4} 或偶数位 {1,3,5}；
//   步长 3 只翻同一个 mod 3 类：r0 {0,3}、r1 {1,4}、r2 {2,5}；
//   全翻覆盖六类。
// 线段树每个节点维护区间内六个类的正面硬币数，懒标记为 6 位掩码（待翻转的类）。
// 翻转某类时：正面数 = 区间内该类长度 - 原正面数。区间长度按同余类现算。
// 复杂度 O((n+m) log n)。
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 500005;
int n, m;
int f[MAXN];

int cnt[4 * MAXN][6];
int lazy[4 * MAXN];

// 区间 [l,r] 中同余类 c（(pos-1)%6=c）的位置个数
int countClass(int l, int r, int c) {
    int start = l + ((c - (l - 1) % 6) + 6) % 6;
    if (start > r) return 0;
    return 1 + (r - start) / 6;
}

void apply(int node, int l, int r, int mask) {
    for (int c = 0; c < 6; ++c) {
        if (mask >> c & 1)
            cnt[node][c] = countClass(l, r, c) - cnt[node][c];
    }
    lazy[node] ^= mask;
}

void pushDown(int node, int l, int r) {
    if (!lazy[node]) return;
    int mid = (l + r) >> 1;
    apply(node << 1, l, mid, lazy[node]);
    apply(node << 1 | 1, mid + 1, r, lazy[node]);
    lazy[node] = 0;
}

void build(int node, int l, int r) {
    if (l == r) {
        cnt[node][(l - 1) % 6] = f[l];
        return;
    }
    int mid = (l + r) >> 1;
    build(node << 1, l, mid);
    build(node << 1 | 1, mid + 1, r);
    for (int c = 0; c < 6; ++c)
        cnt[node][c] = cnt[node << 1][c] + cnt[node << 1 | 1][c];
}

void update(int node, int l, int r, int ql, int qr, int mask) {
    if (ql <= l && r <= qr) {
        apply(node, l, r, mask);
        return;
    }
    pushDown(node, l, r);
    int mid = (l + r) >> 1;
    if (ql <= mid) update(node << 1, l, mid, ql, qr, mask);
    if (qr > mid) update(node << 1 | 1, mid + 1, r, ql, qr, mask);
    for (int c = 0; c < 6; ++c)
        cnt[node][c] = cnt[node << 1][c] + cnt[node << 1 | 1][c];
}

int query(int node, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        int sum = 0;
        for (int c = 0; c < 6; ++c) sum += cnt[node][c];
        return sum;
    }
    pushDown(node, l, r);
    int mid = (l + r) >> 1, sum = 0;
    if (ql <= mid) sum += query(node << 1, l, mid, ql, qr);
    if (qr > mid) sum += query(node << 1 | 1, mid + 1, r, ql, qr);
    return sum;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; ++i) cin >> f[i];
    build(1, 1, n);

    const int ODD = (1 << 0) | (1 << 2) | (1 << 4);   // 奇数位
    const int EVEN = (1 << 1) | (1 << 3) | (1 << 5);  // 偶数位
    // mod 3 三类：pos%3=0 -> c{2,5}，=1 -> c{0,3}，=2 -> c{1,4}
    const int M3[3] = {
        (1 << 2) | (1 << 5),
        (1 << 0) | (1 << 3),
        (1 << 1) | (1 << 4)
    };
    const int ALL = 63;

    while (m--) {
        int op, x, y;
        cin >> op >> x >> y;
        if (op == 1) {
            int mask = (x & 1) ? ODD : EVEN;
            update(1, 1, n, x, y, mask);
        } else if (op == 2) {
            update(1, 1, n, x, y, M3[x % 3]);
        } else if (op == 3) {
            update(1, 1, n, x, y, ALL);
        } else {
            cout << query(1, 1, n, x, y) << '\n';
        }
    }
    return 0;
}
