// 传送门（求 Σ x·f(x)）  O((n+q) log n)
//
// 模型：把每条"竖直通道"看成一根线/一条轨迹。一对传送门 (a,b,y) 等价于：
// 在高度 y 处把位于 a、b 的两条轨迹互换（a 下方接 b 上方，b 下方接 a 上方）。
// 因此 f = τ_ym ∘ ... ∘ τ_y1 （按高度从小到大依次作用）。
//
// 关键结构：把每个"传送门端点"拆成上下两个半边节点 (below / above)，
//   竖直方向：同一 x 上按高度排序 h1<h2<... 连线 P_x-B1, A1-B2, ..., Ak-P_x
//             （P_x 把底部点与顶部点粘成同一个点）
//   水平方向：Ba-Ab, Bb-Aa   （注意是"交叉"接法）
// 这样每个节点度数恰为 2，整体是若干互不相交的环；环上各 P 点的循环次序
// 就是置换 f 的一个循环。于是
//     答案 = Σ_{每个环} Σ_{环上相邻的 P 点 u,v} w(u)·w(v)   （w(P_x)=x，其余点权为 0）
// 插入/删除一个传送门 = 切断 2 条边 + 接上新的边（局部 O(1) 次改链），
// 用带父指针、可区间翻转的 Treap 维护每个环的线性序列即可：
//   节点存 lp/rp（段内最左/最右 P 点权值）与 isum（段内相邻 P 点乘积和），
//   合并时 isum = isum_l + isum_r + (跨过根节点的那些相邻对)。
// 序列"闭合"标记 cl 表示首尾相连，闭合时额外贡献 lp·rp。

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static const int MAXS = 505000;
int lc[MAXS], rc[MAXS], par_[MAXS], sz[MAXS], Wt[MAXS];
unsigned pri[MAXS];
ll isum[MAXS], LP[MAXS], RP[MAXS];
bool rv[MAXS], cl[MAXS];
int NN = 0;
ll ans = 0;

unsigned rstate = 2463534242u;
inline unsigned rnd() { rstate ^= rstate << 13; rstate ^= rstate >> 17; rstate ^= rstate << 5; return rstate; }

inline void pull(int x) {
    int l = lc[x], r = rc[x];
    sz[x] = sz[l] + sz[r] + 1;
    ll a = RP[l], c = LP[r], wx = Wt[x];
    LP[x] = LP[l] ? LP[l] : (wx ? wx : LP[r]);
    RP[x] = RP[r] ? RP[r] : (wx ? wx : RP[l]);
    isum[x] = isum[l] + isum[r] + (wx ? (a * wx + wx * c) : (a * c));
}
inline void applyRev(int x) { if (!x) return; swap(lc[x], rc[x]); swap(LP[x], RP[x]); rv[x] ^= 1; }
inline void push(int x) { if (rv[x]) { applyRev(lc[x]); applyRev(rc[x]); rv[x] = 0; } }

int rootOf(int x) { while (par_[x]) x = par_[x]; return x; }

static int STK[MAXS];
int getRank(int x) {
    int t = 0, y = x;
    while (y) { STK[t++] = y; y = par_[y]; }
    for (int i = t - 1; i >= 0; i--) push(STK[i]);
    int r = sz[lc[x]];
    while (par_[x]) {
        int p = par_[x];
        if (rc[p] == x) r += sz[lc[p]] + 1;
        x = p;
    }
    return r;
}

void split(int x, int k, int &a, int &b) {          /* 前 k 个节点给 a */
    if (!x) { a = b = 0; return; }
    push(x);
    if (sz[lc[x]] >= k) {
        int A, B, t = lc[x];
        split(t, k, A, B);
        a = A; lc[x] = B; if (B) par_[B] = x;
        b = x; pull(b); par_[b] = 0;
    } else {
        int A, B, t = rc[x];
        split(t, k - sz[lc[x]] - 1, A, B);
        rc[x] = A; if (A) par_[A] = x;
        a = x; b = B; pull(a); par_[a] = 0;
    }
}

int merge_(int a, int b) {
    if (!a) { if (b) par_[b] = 0; return b; }
    if (!b) { if (a) par_[a] = 0; return a; }
    if (pri[a] < pri[b]) {
        push(a);
        int t = merge_(rc[a], b); rc[a] = t; if (t) par_[t] = a;
        pull(a); par_[a] = 0; return a;
    } else {
        push(b);
        int t = merge_(a, lc[b]); lc[b] = t; if (t) par_[t] = b;
        pull(b); par_[b] = 0; return b;
    }
}

/* ---------- 全局答案的增量维护 ---------- */
inline ll C(int r) { if (!r) return 0; return isum[r] + (cl[r] ? LP[r] * RP[r] : 0); }
void openIt(int r) { if (r && cl[r]) { ans -= C(r); cl[r] = 0; ans += C(r); } }
void closeIt(int r) { if (r && !cl[r]) { ans -= C(r); cl[r] = 1; ans += C(r); } }
void splitTop(int r, int k, int &a, int &b) {
    ans -= C(r); cl[r] = 0;
    split(r, k, a, b);
    if (a) cl[a] = 0;
    if (b) cl[b] = 0;
    ans += C(a) + C(b);
}
int mergeTop(int a, int b) {
    ans -= C(a) + C(b);
    int r = merge_(a, b);
    if (r) cl[r] = 0;
    ans += C(r);
    return r;
}

/* 切断序列中相邻两点 u,v 之间的边 */
void cutEdge(int u, int v) {
    int ru = rootOf(u);
    int a1 = getRank(u), b1 = getRank(v);
    if (cl[ru]) {                         /* 环：切成一条开路径（旋转） */
        int s = sz[ru];
        if ((a1 == s - 1 && b1 == 0) || (b1 == s - 1 && a1 == 0)) { openIt(ru); return; }
        int k = min(a1, b1) + 1, A, B;
        splitTop(ru, k, A, B);
        mergeTop(B, A);
    } else {                              /* 开路径：从中间切断 -> 两条路径 */
        int k = min(a1, b1) + 1, A, B;
        splitTop(ru, k, A, B);
    }
}

/* 把 x 所在路径的 x 端，经 mid 序列，接到 y 所在路径的 y 端 */
void joinPaths(int x, int y, int mid) {
    int rx = rootOf(x);
    if (getRank(x) != sz[rx] - 1) { applyRev(rx); }
    int ry = rootOf(y);
    if (getRank(y) != 0) { applyRev(ry); }
    rx = rootOf(x); ry = rootOf(y);
    if (rx == ry) { int nr = mergeTop(mid, rx); closeIt(nr); }
    else { int t = mergeTop(rx, mid); mergeTop(t, ry); }
}

/* ---------- 每个 x 的端点按高度有序 ---------- */
set<ll> S;                                  /* key = (x<<32)|y */
map<ll, pair<int,int> > ep;                 /* key -> {下方半边的B节点, 上方半边的A节点} */

void getLU(int x, int y, int &L, int &U) {   /* 高度 y 处该 x 的下/上邻居节点 */
    ll key = ((ll)x << 32) | (unsigned)y;
    set<ll>::iterator it = S.lower_bound(key);
    if (it != S.end() && (int)(*it >> 32) == x) U = ep[*it].first; else U = x;   /* x 即 P_x 的编号 */
    if (it != S.begin()) {
        set<ll>::iterator jt = it; --jt;
        if ((int)(*jt >> 32) == x) L = ep[*jt].second; else L = x;
    } else L = x;
}

int main() {
    int n, q;
    if (scanf("%d %d", &n, &q) != 2) return 0;
    vector<int> oa(q), ob(q), oy(q);
    vector<char> oc(q);
    for (int i = 0; i < q; i++) {
        char c[8]; int a, b, y;
        scanf("%s %d %d %d", c, &a, &b, &y);
        oc[i] = c[0]; oa[i] = a; ob[i] = b; oy[i] = y;
    }

    for (int x = 1; x <= n; x++) {           /* 位置节点 1..n，权值即 x */
        ++NN; sz[NN] = 1; Wt[NN] = x; LP[NN] = RP[NN] = x; cl[NN] = 1; pri[NN] = rnd();
    }
    for (ll x = 1; x <= n; x++) ans += x * x;   /* 初始 f(x)=x */

    map<array<int,3>, array<int,4> > nodes;    /* (a,b,y) -> 4 个半边节点 */

    for (int i = 0; i < q; i++) {
        int a = oa[i], b = ob[i], y = oy[i];
        if (oc[i] == '+') {
            int ids[4];
            for (int j = 0; j < 4; j++) {
                ++NN; sz[NN] = 1; pri[NN] = rnd(); ids[j] = NN;
            }
            int Ba = ids[0], Aa = ids[1], Bb = ids[2], Ab = ids[3];
            nodes[array<int,3>{a, b, y}] = array<int,4>{Ba, Aa, Bb, Ab};

            int La, Ua, Lb, Ub;
            getLU(a, y, La, Ua);
            getLU(b, y, Lb, Ub);

            if (La == Ua) openIt(rootOf(La)); else cutEdge(La, Ua);
            if (Lb == Ub) openIt(rootOf(Lb)); else cutEdge(Lb, Ub);

            ll ka = ((ll)a << 32) | (unsigned)y, kb = ((ll)b << 32) | (unsigned)y;
            S.insert(ka); ep[ka] = make_pair(Ba, Aa);
            S.insert(kb); ep[kb] = make_pair(Bb, Ab);

            int m1 = merge_(Ba, Ab);        /* 序列 [B_a, A_b] */
            int m2 = merge_(Bb, Aa);        /* 序列 [B_b, A_a] */
            joinPaths(La, Ub, m1);
            joinPaths(Lb, Ua, m2);
        } else {
            array<int,3> key{a, b, y};
            map<array<int,3>, array<int,4> >::iterator itf = nodes.find(key);
            int Ba = (*itf).second[0], Aa = (*itf).second[1], Bb = (*itf).second[2], Ab = (*itf).second[3];
            nodes.erase(itf);

            ll ka = ((ll)a << 32) | (unsigned)y, kb = ((ll)b << 32) | (unsigned)y;
            S.erase(ka); ep.erase(ka); S.erase(kb); ep.erase(kb);

            int La, Ua, Lb, Ub;
            getLU(a, y, La, Ua);
            getLU(b, y, Lb, Ub);

            cutEdge(La, Ba); cutEdge(Ab, Ub);
            cutEdge(Lb, Bb); cutEdge(Aa, Ua);

            joinPaths(La, Ua, 0);
            joinPaths(Lb, Ub, 0);
        }
        printf("%lld\n", ans);
    }
    return 0;
}
