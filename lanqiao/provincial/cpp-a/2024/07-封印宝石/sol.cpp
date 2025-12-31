// 蓝桥杯 2024 省赛 C/C++ A 组 G · 封印宝石
//
// 题意：宝石 i 可放进盒子 j ≤ i，消耗 i-j 体力，总消耗 ≤ k；每盒至多一颗宝石，
//   相邻盒子不能放魔力值相同的宝石。求字典序最大的盒子序列（空盒记 -1）。
// 做法：贪心从左往右填。第 j 个盒子在剩余体力 rem 下最多能取到下标 j+rem 的宝石，
//   所以要在「未被取用且下标 ∈ [j, j+rem]」里选魔力值最大的（不能等于前一盒的魔力值）；
//   同值取最小下标（最省体力，且把更晚过期的那颗留给后面）。
//   实现：把魔力值离散化，对每个值维护「未用过下标」的递增列表与队首指针；
//   线段树按值域存每个值队首下标的最小值，于是「值最大且队首 ≤ j+rem」可以在树上
//   从右往左一次下降求出（要跳过前一盒的值，就查它左右两段区间）。随着 j 前进，
//   下标 < j 的宝石直接出队（每个下标只出队一次）。
// 复杂度：O((n + V) log V)
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int INF = 0x3f3f3f3f;

static char buf[1 << 20];
static int bpos = 0, blen = 0;
static inline int gc() {
    if (bpos == blen) { blen = (int)fread(buf, 1, sizeof(buf), stdin); bpos = 0; if (blen <= 0) return -1; }
    return buf[bpos++];
}
static inline ll readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    ll x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

int main() {
    int n = (int)readInt();
    ll K = readInt();
    vector<int> a(n + 1);
    vector<int> allv;
    allv.reserve(n);
    for (int i = 1; i <= n; ++i) { a[i] = (int)readInt(); allv.push_back(a[i]); }

    sort(allv.begin(), allv.end());
    allv.erase(unique(allv.begin(), allv.end()), allv.end());
    int V = (int)allv.size();

    // 每个值对应的「未用下标」列表（递增），用 ptr 表示队首位置
    vector<vector<int>> pos(V);
    vector<int> ptr(V, 0);
    vector<int> idOf(n + 1);
    for (int i = 1; i <= n; ++i) {
        int id = (int)(lower_bound(allv.begin(), allv.end(), a[i]) - allv.begin());
        idOf[i] = id;
        pos[id].push_back(i);
    }

    int sz = 1;
    while (sz < V) sz <<= 1;
    vector<int> seg(2 * sz, INF);
    auto headOf = [&](int v) {
        return ptr[v] < (int)pos[v].size() ? pos[v][ptr[v]] : INF;
    };
    for (int v = 0; v < V; ++v) seg[sz + v] = headOf(v);
    for (int t = sz - 1; t >= 1; --t) seg[t] = min(seg[t << 1], seg[t << 1 | 1]);
    auto update = [&](int v) {
        int t = sz + v;
        seg[t] = headOf(v);
        for (t >>= 1; t; t >>= 1) seg[t] = min(seg[t << 1], seg[t << 1 | 1]);
    };

    // 在值域 [ql, qr] 内找「队首下标 <= R」的最大值编号，找不到返回 -1
    function<int(int, int, int, int, int, int)> findRight = [&](int t, int l, int r, int ql, int qr, int R) -> int {
        if (qr < l || r < ql || seg[t] > R) return -1;
        if (l == r) return l;
        int mid = (l + r) >> 1;
        int res = findRight(t << 1 | 1, mid + 1, r, ql, qr, R);
        if (res != -1) return res;
        return findRight(t << 1, l, mid, ql, qr, R);
    };

    vector<int> ans(n + 1, -1);
    vector<char> used(n + 1, 0);
    ll rem = K;
    int prevId = -1;          // 前一盒的值的编号；空盒时为 -1（无限制）
    int expire = 1;

    for (int j = 1; j <= n; ++j) {
        // 下标 < j 的宝石再也放不进去，出队
        while (expire < j) {
            if (!used[expire]) {
                int id = idOf[expire];
                if (ptr[id] < (int)pos[id].size() && pos[id][ptr[id]] == expire) {
                    ++ptr[id];
                    update(id);
                }
            }
            ++expire;
        }

        ll rightLL = (ll)j + rem;
        int R = (int)min<ll>(rightLL, n);
        int best = -1;
        if (R >= j) {
            if (prevId != -1) {
                int c1 = (prevId > 0) ? findRight(1, 0, sz - 1, 0, prevId - 1, R) : -1;
                int c2 = (prevId + 1 < V) ? findRight(1, 0, sz - 1, prevId + 1, V - 1, R) : -1;
                best = max(c1, c2);
            } else {
                best = findRight(1, 0, sz - 1, 0, V - 1, R);
            }
        }

        if (best == -1) {                     // 没有可用宝石，盒子留空
            ans[j] = -1;
            prevId = -1;
            continue;
        }
        int p = pos[best][ptr[best]];
        ans[j] = allv[best];
        rem -= (ll)p - j;
        used[p] = 1;
        ++ptr[best];
        update(best);
        prevId = best;
    }

    for (int i = 1; i <= n; ++i) printf("%d%c", ans[i], i == n ? '\n' : ' ');
    return 0;
}
