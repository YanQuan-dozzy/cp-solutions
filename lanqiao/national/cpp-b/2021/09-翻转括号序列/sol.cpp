// 蓝桥杯 2021 国赛 C/C++ B 组 · I · 翻转括号序列
// 题意：区间翻转括号；查询以 L 为左端点的最长合法括号序列右端点，不存在输出 0。
// 做法：左括号 +1、右括号 -1，维护前缀和 P。合法 [L,R] 等价于 P[R]=P[L-1] 且 [L,R] 内 P ≥ P[L-1]。
//       线段树维护区间前缀和的最小/最大值，支持区间取反、区间加两种懒标记；查询在线段树上二分。
// 复杂度 O((n+m) log n)；n ≤ 1e6，m ≤ 2e5。同题见 cpp-a/2021/08-翻转括号序列。
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

static inline ll readInt() {
    ll ret = 0;
    bool flag = false;
    char ch = getchar();
    while (ch < '0' || ch > '9') {
        if (ch == '-') flag = true;
        ch = getchar();
    }
    while (ch >= '0' && ch <= '9' && ch != EOF) {
        ret = ret * 10 + ch - '0';
        ch = getchar();
    }
    return flag ? -ret : ret;
}

#define lc(p) (p << 1)
#define rc(p) (p << 1 | 1)

const int N = 1000005;

int n, m;
int presum[N];
char s[N];

struct Node {
    int l, r;
    int mmax, mmin;
    int tagRev, tagAdd;
} tree[N << 2];

// 区间取反：最值变号，加法标记随之取反
void amendRev(Node &p) {
    int tmax = p.mmax, tmin = p.mmin;
    p.mmax = -tmin;
    p.mmin = -tmax;
    p.tagRev ^= 1;
    p.tagAdd *= -1;
}

void amendAdd(Node &p, int val) {
    p.mmax += val;
    p.mmin += val;
    p.tagAdd += val;
}

void pushUp(int p) {
    tree[p].mmax = max(tree[lc(p)].mmax, tree[rc(p)].mmax);
    tree[p].mmin = min(tree[lc(p)].mmin, tree[rc(p)].mmin);
}

void pushDown(int p) {
    if (tree[p].tagRev) {
        amendRev(tree[lc(p)]);
        amendRev(tree[rc(p)]);
        tree[p].tagRev = 0;
    }
    if (tree[p].tagAdd) {
        amendAdd(tree[lc(p)], tree[p].tagAdd);
        amendAdd(tree[rc(p)], tree[p].tagAdd);
        tree[p].tagAdd = 0;
    }
}

void build(int p, int l, int r) {
    tree[p].l = l;
    tree[p].r = r;
    tree[p].mmax = tree[p].mmin = presum[l];
    tree[p].tagRev = tree[p].tagAdd = 0;
    if (l == r) return;
    int mid = (l + r) >> 1;
    build(lc(p), l, mid);
    build(rc(p), mid + 1, r);
    pushUp(p);
}

void updateRev(int p, int x, int y) {
    if (x > y) return;
    if (x <= tree[p].l && tree[p].r <= y) {
        amendRev(tree[p]);
        return;
    }
    pushDown(p);
    int mid = (tree[p].l + tree[p].r) >> 1;
    if (x <= mid) updateRev(lc(p), x, y);
    if (y > mid) updateRev(rc(p), x, y);
    pushUp(p);
}

void updateAdd(int p, int x, int y, int val) {
    if (x > y) return;
    if (x <= tree[p].l && tree[p].r <= y) {
        amendAdd(tree[p], val);
        return;
    }
    pushDown(p);
    int mid = (tree[p].l + tree[p].r) >> 1;
    if (x <= mid) updateAdd(lc(p), x, y, val);
    if (y > mid) updateAdd(rc(p), x, y, val);
    pushUp(p);
}

int queryMin(int p, int x, int y) {
    if (x == 0 && y == 0) return 0;
    if (x <= tree[p].l && tree[p].r <= y) return tree[p].mmin;
    pushDown(p);
    int mid = (tree[p].l + tree[p].r) >> 1;
    int ans = INT_MAX;
    if (x <= mid) ans = min(ans, queryMin(lc(p), x, y));
    if (y > mid) ans = min(ans, queryMin(rc(p), x, y));
    return ans;
}

// 翻转括号 [x,y]
void flip(int x, int y) {
    int a = queryMin(1, x - 1, x - 1);  // 旧 P[x-1]
    int b = queryMin(1, y, y);          // 旧 P[y]
    // [x,y]：P[i] -> 2P[x-1] - P[i]（先取反再加 2a）
    updateRev(1, x, y);
    updateAdd(1, x, y, 2 * a);
    // [y+1,n]：P[i] -> P[i] - 2(P[y]-P[x-1])
    updateAdd(1, y + 1, n, 2 * (a - b));
}

int main() {
    n = (int)readInt();
    m = (int)readInt();
    scanf("%s", s + 1);
    for (int i = 1; i <= n; ++i) {
        presum[i] = presum[i - 1] + (s[i] == '(' ? 1 : -1);
    }
    build(1, 1, n);

    while (m--) {
        int op = (int)readInt();
        if (op == 1) {
            int x = (int)readInt();
            int y = (int)readInt();
            flip(x, y);
        } else {
            int L = (int)readInt();
            int key = queryMin(1, L - 1, L - 1);
            int lo = L, hi = n, ans = L - 1;
            while (lo <= hi) {
                int mid = (lo + hi) >> 1;
                int mmin = queryMin(1, L, mid);
                // 左段已跌破目标，或后缀再无等于目标的位置，右端点需左移
                if (mmin < key || (mmin >= key && queryMin(1, mid, n) > key))
                    hi = mid - 1;
                else
                    lo = mid + 1;
            }
            if (hi >= L && queryMin(1, hi, hi) == key)
                printf("%d\n", hi);
            else
                printf("0\n");
        }
    }
    return 0;
}
