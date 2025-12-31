// 蓝桥杯 2020 省赛 第三场 C/C++ B 组 · J · 旅行家
// 组别：C/C++ A 组 · C/C++ B 组（洛谷 P8726）
//
// 题意：n 个岛屿，只能从小岛号走向大岛号。第 i 岛有 T_i 人，住宿扣 F_i 点 RP。
//       离开 j 时先让 RP 折半（向零取整），再扣 F_j，到达 i 时增加 T_i*T_j 点 RP。
//       从 1 号岛、0 点 RP 出发，可任意停留，求最终能得到的最大 RP。
// 做法：设 dp[i] 为「到达 i 时（已做完好事、未扣 i 的住宿）」的最大 RP，则
//         dp[i] = max_{j<i} ( dp[j]/2 - F_j + T_i*T_j )
//       折半是单调不减的，所以固定前驱 j 时取最大的 dp[j] 一定最优，DP 成立。
//       令 y = (T_j) * x + (dp[j]/2 - F_j)，x 取 T_i，就把转移看成「插入若干直线、查询
//       单点最大值」，用李超线段树维护即可，避免 O(n^2)。
// 复杂度：O(n log maxT)，n <= 5e5、T_i <= 20000。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct Line {
    ll m = 0, b = 0;
    ll val(ll x) const { return m * x + b; }
};

// 快速读入（n 可达 5e5，两行共 1e6 个整数，用 scanf 会明显偏慢）
namespace IO {
static char buf[1 << 16];
static int len = 0, pos = 0;
static inline char gc() {
    if (pos == len) {
        len = (int)fread(buf, 1, sizeof(buf), stdin);
        pos = 0;
        if (len <= 0) return 0;
    }
    return buf[pos++];
}
static inline bool readInt(ll &x) {
    char c = gc();
    while (c && (c < '0' || c > '9') && c != '-') c = gc();
    if (!c) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    if (neg) x = -x;
    return true;
}
}  // namespace IO

static int N;                 // 查询的 x 范围 [1, N]
static vector<Line> tr;
static vector<char> has;

static void add(int node, int l, int r, Line nw) {
    if (!has[node]) { tr[node] = nw; has[node] = 1; return; }
    int mid = (l + r) >> 1;
    bool left = nw.val(l) > tr[node].val(l);
    bool mif = nw.val(mid) > tr[node].val(mid);
    if (mif) swap(tr[node], nw);          // 中点更优者留在本节点
    if (l == r) return;
    if (left != mif) add(node << 1, l, mid, nw);
    else add(node << 1 | 1, mid + 1, r, nw);
}

static ll qry(int node, int l, int r, int x) {
    ll res = has[node] ? tr[node].val(x) : LLONG_MIN / 4;
    if (l == r) return res;
    int mid = (l + r) >> 1;
    if (x <= mid) return max(res, qry(node << 1, l, mid, x));
    return max(res, qry(node << 1 | 1, mid + 1, r, x));
}

int main() {
    ll nn;
    if (!IO::readInt(nn)) return 0;
    int n = (int)nn;
    vector<ll> T(n + 1), F(n + 1);
    for (int i = 1; i <= n; ++i) IO::readInt(T[i]);
    for (int i = 1; i <= n; ++i) IO::readInt(F[i]);

    N = 1;
    for (int i = 1; i <= n; ++i) N = max(N, (int)T[i]);   // T_i <= 20000
    tr.assign(4 * N + 4, Line());
    has.assign(4 * N + 4, 0);

    // 1 号岛：初始 0 点 RP；离开它时要扣 F_1
    add(1, 1, N, Line{T[1], -F[1]});
    ll ans = 0;                                            // 也可以就停在 1 号岛
    for (int i = 2; i <= n; ++i) {
        ll best = qry(1, 1, N, (int)T[i]);
        ans = max(ans, best);
        add(1, 1, N, Line{T[i], best / 2 - F[i]});          // 折半向零取整
    }
    printf("%lld\n", ans);
    return 0;
}
