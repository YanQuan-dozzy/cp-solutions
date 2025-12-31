// 蓝桥杯 2022 省赛 C/C++ A 组 H · 扫描游戏
//
// 题意：棒绕原点顺时针旋转（初始指向 +Y，长度 L）。扫到物件 i 时棒长立即增加 z_i、物件消失，
//       增长后立刻碰到的物件视为同时消失。按消失时间给排名（同时消失并列，排名 = 之前已消失
//       数量 + 1），永不消失输出 -1。
// 做法：把物件按「从 +Y 起顺时针的极角」排序分组（用象限 + 叉积整数比较，避免浮点误差），
//       每组内按到原点距离升序。线段树每个叶子存该角度组「尚未消失物件的最小距离」，
//       支持「查询从位置 p 起顺时针第一个 min<=L^2 的组」。
//       由于棒长只增不减，一次事件就是：从当前角度顺时针找第一个能扫到的组，
//       在该组内不断弹出距离 <= 当前 L 的物件（每弹一个 L 增大，可能继续弹出同组更远的），
//       这一批并列同一排名；若无任何组可达，剩余物件永远扫不到。
// 复杂度：O(n log n)。
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef unsigned long long ull;

const ll INF = (ll)4e18;
const int MAXN = 200005;

int n;
ll L0;
struct Node {
    ll ax, ay;   // 极角方向向量
    ll len2;     // 到原点距离平方
    ll z;
    int id;
} a[MAXN];

int quad(ll x, ll y) {           // 以 +Y 为 0、顺时针递增划分 [0,2π) 成 4 个象限
    if (y > 0 && x >= 0) return 0;
    if (x > 0 && y <= 0) return 1;
    if (y < 0 && x <= 0) return 2;
    return 3;                    // x < 0 && y >= 0
}

__int128 cross(const Node &u, const Node &v) {
    return (__int128)u.ax * v.ay - (__int128)u.ay * v.ax;
}

bool sameDir(const Node &u, const Node &v) {
    return quad(u.ax, u.ay) == quad(v.ax, v.ay) && cross(u, v) == 0;
}

// 极角升序；同角度按距离升序
bool cmpAngle(const Node &u, const Node &v) {
    int qu = quad(u.ax, u.ay), qv = quad(v.ax, v.ay);
    if (qu != qv) return qu < qv;
    __int128 c = cross(u, v);
    if (c != 0) return c < 0;
    return u.len2 < v.len2;
}

// ---------- 线段树（区间最小值 + 找第一个 <= lim 的位置） ----------
int SZ;
vector<ll> seg;

void build(int g, const vector<ll> &val) {
    SZ = 1;
    while (SZ < g) SZ <<= 1;
    seg.assign(2 * SZ, INF);
    for (int i = 0; i < g; ++i) seg[SZ + i] = val[i];
    for (int i = SZ - 1; i >= 1; --i) seg[i] = min(seg[i << 1], seg[i << 1 | 1]);
}

void update(int pos, ll v) {
    int p = SZ + pos;
    seg[p] = v;
    for (p >>= 1; p >= 1; p >>= 1) seg[p] = min(seg[p << 1], seg[p << 1 | 1]);
}

int findFirst(int node, int nl, int nr, int l, int r, ll lim) {
    if (nr <= l || r <= nl || seg[node] > lim) return -1;
    if (nr - nl == 1) return nl;
    int mid = (nl + nr) >> 1;
    int res = findFirst(node << 1, nl, mid, l, r, lim);
    if (res >= 0) return res;
    return findFirst(node << 1 | 1, mid, nr, l, r, lim);
}

int main() {
    scanf("%d %lld", &n, &L0);
    for (int i = 0; i < n; ++i) {
        ll x, y, z;
        scanf("%lld %lld %lld", &x, &y, &z);
        a[i].id = i;
        a[i].z = z;
        a[i].len2 = x * x + y * y;
        if (x == 0 && y == 0) {
            a[i].ax = 0;
            a[i].ay = 1;         // 原点物件当作在 +Y 方向上
        } else {
            a[i].ax = x;
            a[i].ay = y;
        }
    }
    sort(a, a + n, cmpAngle);

    // 按极角分组
    vector<int> start;                       // 每组的起始下标
    for (int i = 0; i < n; ++i)
        if (i == 0 || !sameDir(a[i - 1], a[i])) start.push_back(i);
    start.push_back(n);
    int gn = (int)start.size() - 1;          // 组数
    vector<int> ptr(gn, 0);                  // 组内已弹出个数
    vector<ll> init(gn);
    for (int g = 0; g < gn; ++g) init[g] = a[start[g]].len2;   // 组内已按距离升序

    build(gn, init);

    vector<int> ans(n, -1);
    // L 可能增长到 2e14，平方会溢出 long long；而任一物件到原点距离 < 1.5e9，
    // 所以把 L 截断到 1.5e9 不影响比较，且 L^2 <= 2.25e18 < INF，空叶子不会被误判为可达
    const ll CAP = 1500000000LL;
    ll L = min(L0, CAP);
    ll L2 = L * L;
    int cur = 0, removed = 0;
    while (true) {
        int g = findFirst(1, 0, SZ, cur, gn, L2);
        if (g < 0) g = findFirst(1, 0, SZ, 0, cur, L2);
        if (g < 0 || g >= gn) break;
        cur = g;
        int rank = removed + 1;
        while (ptr[g] < start[g + 1] - start[g]) {
            int idx = start[g] + ptr[g];
            if (a[idx].len2 > L2) break;
            ans[a[idx].id] = rank;
            L = min(L + a[idx].z, CAP);
            L2 = L * L;
            ++ptr[g];
            ++removed;
        }
        ll nxt = (ptr[g] < start[g + 1] - start[g]) ? a[start[g] + ptr[g]].len2 : INF;
        update(g, nxt);
    }
    for (int i = 0; i < n; ++i) printf("%d%c", ans[i], i + 1 == n ? '\n' : ' ');
    return 0;
}
