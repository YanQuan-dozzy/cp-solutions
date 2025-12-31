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
/* 序列 Treap 的结点：原来 11 个并行数组，一次 pull 要碰 6~7 条 cache line；
   收成一个 64 字节（正好一条 cache line）的结构体，每个结点只缺一次页。 */
struct alignas(64) TNode {
    int lc, rc, par, sz;
    int w;
    unsigned pri;
    ll lp, rp, isum;
    unsigned char rv, cl;
};
TNode T[MAXS];
int NN = 0;
ll ans = 0;

unsigned rstate = 2463534242u;
inline unsigned rnd() { rstate ^= rstate << 13; rstate ^= rstate >> 17; rstate ^= rstate << 5; return rstate; }

inline void pull(int x) {
    int l = T[x].lc, r = T[x].rc;
    T[x].sz = T[l].sz + T[r].sz + 1;
    ll a = T[l].rp, c = T[r].lp, wx = T[x].w;
    T[x].lp = T[l].lp ? T[l].lp : (wx ? wx : T[r].lp);
    T[x].rp = T[r].rp ? T[r].rp : (wx ? wx : T[l].rp);
    T[x].isum = T[l].isum + T[r].isum + (wx ? (a * wx + wx * c) : (a * c));
}
inline void applyRev(int x) { if (!x) return; swap(T[x].lc, T[x].rc); swap(T[x].lp, T[x].rp); T[x].rv ^= 1; }
inline void push(int x) { if (T[x].rv) { applyRev(T[x].lc); applyRev(T[x].rc); T[x].rv = 0; } }

int rootOf(int x) { while (T[x].par) x = T[x].par; return x; }

static int STK[MAXS];
int getRank(int x) {
    int t = 0, y = x;
    while (y) { STK[t++] = y; y = T[y].par; }
    for (int i = t - 1; i >= 0; i--) push(STK[i]);
    int r = T[T[x].lc].sz;
    while (T[x].par) {
        int p = T[x].par;
        if (T[p].rc == x) r += T[T[p].lc].sz + 1;
        x = p;
    }
    return r;
}

void split(int x, int k, int &a, int &b) {          /* 前 k 个节点给 a */
    if (!x) { a = b = 0; return; }
    push(x);
    if (T[T[x].lc].sz >= k) {
        int A, B, t = T[x].lc;
        split(t, k, A, B);
        a = A; T[x].lc = B; if (B) T[B].par = x;
        b = x; pull(b); T[b].par = 0;
    } else {
        int A, B, t = T[x].rc;
        split(t, k - T[T[x].lc].sz - 1, A, B);
        T[x].rc = A; if (A) T[A].par = x;
        a = x; b = B; pull(a); T[a].par = 0;
    }
}

int merge_(int a, int b) {
    if (!a) { if (b) T[b].par = 0; return b; }
    if (!b) { if (a) T[a].par = 0; return a; }
    if (T[a].pri < T[b].pri) {
        push(a);
        int t = merge_(T[a].rc, b); T[a].rc = t; if (t) T[t].par = a;
        pull(a); T[a].par = 0; return a;
    } else {
        push(b);
        int t = merge_(a, T[b].lc); T[b].lc = t; if (t) T[t].par = b;
        pull(b); T[b].par = 0; return b;
    }
}

/* ---------- (a,b,y) -> 四个半边节点 的开放寻址哈希表 ---------- */
static inline uint64_t pkey(int a, int b, int y) {
    return ((uint64_t)(uint32_t)y << 34) | ((uint64_t)(uint32_t)a << 17) | (uint64_t)(uint32_t)b;
}
struct HMap {
    static const size_t CAP = 1u << 19;          /* q ≤ 1e5，负载不到 20% */
    static const uint64_t TOMB = ~(uint64_t)0;   /* y < 2^30，真实键不可能全 1 */
    uint64_t k[CAP];
    int v[CAP][4];
    void init() { memset(k, 0, sizeof k); }
    static inline size_t h(uint64_t key) { return (size_t)((key * 0x9E3779B97F4A7C15ULL) >> 45); }
    void put(uint64_t key, int B, int A, int B2, int A2) {
        size_t i = h(key), firstTomb = (size_t)-1;
        for (;;) {
            if (k[i] == 0) {
                size_t at = (firstTomb != (size_t)-1) ? firstTomb : i;
                k[at] = key; v[at][0] = B; v[at][1] = A; v[at][2] = B2; v[at][3] = A2;
                return;
            }
            if (k[i] == TOMB) { if (firstTomb == (size_t)-1) firstTomb = i; }
            else if (k[i] == key) { v[i][0] = B; v[i][1] = A; v[i][2] = B2; v[i][3] = A2; return; }
            if (++i == CAP) i = 0;
        }
    }
    void get(uint64_t key, int &B, int &A, int &B2, int &A2) const {
        size_t i = h(key);
        while (k[i] != 0) {
            if (k[i] == key) { B = v[i][0]; A = v[i][1]; B2 = v[i][2]; A2 = v[i][3]; return; }
            if (++i == CAP) i = 0;
        }
        B = A = B2 = A2 = 0;
    }
    void del(uint64_t key) {
        size_t i = h(key);
        while (k[i] != 0) {
            if (k[i] == key) { k[i] = TOMB; return; }
            if (++i == CAP) i = 0;
        }
    }
};
HMap HM;

/* ---------- 全局答案的增量维护 ---------- */
inline ll C(int r) { if (!r) return 0; return T[r].isum + (T[r].cl ? T[r].lp * T[r].rp : 0); }
void openIt(int r) { if (r && T[r].cl) { ans -= C(r); T[r].cl = 0; ans += C(r); } }
void closeIt(int r) { if (r && !T[r].cl) { ans -= C(r); T[r].cl = 1; ans += C(r); } }
void splitTop(int r, int k, int &a, int &b) {
    ans -= C(r); T[r].cl = 0;
    split(r, k, a, b);
    if (a) T[a].cl = 0;
    if (b) T[b].cl = 0;
    ans += C(a) + C(b);
}
int mergeTop(int a, int b) {
    ans -= C(a) + C(b);
    int r = merge_(a, b);
    if (r) T[r].cl = 0;
    ans += C(r);
    return r;
}

/* 切断序列中相邻两点 u,v 之间的边 */
void cutEdge(int u, int v) {
    int ru = rootOf(u);
    int a1 = getRank(u), b1 = getRank(v);
    if (T[ru].cl) {                         /* 环：切成一条开路径（旋转） */
        int s = T[ru].sz;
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
    if (getRank(x) != T[rx].sz - 1) { applyRev(rx); }
    int ry = rootOf(y);
    if (getRank(y) != 0) { applyRev(ry); }
    rx = rootOf(x); ry = rootOf(y);
    if (rx == ry) { int nr = mergeTop(mid, rx); closeIt(nr); }
    else { int t = mergeTop(rx, mid); mergeTop(t, ry); }
}

/* ---------- 每个 x 的端点按高度有序 ---------- */
/* key = (x<<32)|y，值把上下两个半边节点打包成一个 uint64（高位 B、低位 A）。
   原来用 set<ll> S + map<ll,pair<int,int>> ep 两棵红黑树（每次插入/删除 2 次 malloc），
   这里换成**静态结点的 Treap**：插入 / 删除 / 求前驱后继都是 O(log n) 且零分配。 */
static const int MAXM = 200005;              /* 每个 '+' 只产生 2 个键 */
ll  mk[MAXM];
uint64_t mv[MAXM];
int ml[MAXM], mr[MAXM];
unsigned mpri[MAXM];
int MN = 0, MROOT = 0;
uint64_t mstate = 88172645463325252ull;
static inline unsigned mrnd() { mstate ^= mstate << 13; mstate ^= mstate >> 7; mstate ^= mstate << 17; return (unsigned)(mstate >> 32); }

static inline uint64_t pack(int B, int A) { return ((uint64_t)(uint32_t)B << 32) | (uint32_t)A; }

int mmerge(int a, int b) {                   /* a 的键全部小于 b 的键 */
    if (!a) return b;
    if (!b) return a;
    if (mpri[a] > mpri[b]) { mr[a] = mmerge(mr[a], b); return a; }
    ml[b] = mmerge(a, ml[b]); return b;
}

int mins(int t, int x) {                     /* 插入新结点 x（键唯一） */
    if (!t) return x;
    if (mk[x] < mk[t]) {
        ml[t] = mins(ml[t], x);
        if (mpri[ml[t]] > mpri[t]) { int y = ml[t]; ml[t] = mr[y]; mr[y] = t; return y; }
    } else {
        mr[t] = mins(mr[t], x);
        if (mpri[mr[t]] > mpri[t]) { int y = mr[t]; mr[t] = ml[y]; ml[y] = t; return y; }
    }
    return t;
}

int mdel(int t, ll key) {
    if (!t) return 0;
    if (key == mk[t]) return mmerge(ml[t], mr[t]);
    if (key < mk[t]) ml[t] = mdel(ml[t], key);
    else             mr[t] = mdel(mr[t], key);
    return t;
}

/* 返回 key 的后继（不存在返回 0）与它的父链信息；顺带求前驱 */
int msucc(ll key, int &pred) {
    pred = 0;
    int t = MROOT, res = 0;
    while (t) {
        if (mk[t] < key) { pred = t; t = mr[t]; }
        else { res = t; t = ml[t]; }
    }
    return res;
}

void getLU(int x, int y, int &L, int &U) {   /* 高度 y 处该 x 的下/上邻居节点 */
    ll key = ((ll)x << 32) | (unsigned)y;
    int pred;
    int it = msucc(key, pred);
    if (it && (int)(mk[it] >> 32) == x) U = (int)(mv[it] >> 32); else U = x;
    if (pred && (int)(mk[pred] >> 32) == x) L = (int)(uint32_t)mv[pred]; else L = x;
}

static char *inbuf;
static size_t inlen;

static inline int nextInt(char *&p) {
    while ((unsigned char)(*p - '0') > 9u) ++p;
    int v = 0;
    do { v = v * 10 + (*p - '0'); ++p; } while ((unsigned char)(*p - '0') <= 9u);
    return v;
}

/* 输出：手写十进制 + 定长缓冲，最后一次 fwrite */
static char obuf[1 << 22];
static size_t olen = 0;

static inline void putLL(ll x) {
    char tmp[24];
    int k = 0;
    if (x == 0) tmp[k++] = '0';
    while (x > 0) { tmp[k++] = char('0' + x % 10); x /= 10; }
    while (k) obuf[olen++] = tmp[--k];
    obuf[olen++] = '\n';
}

int main() {
    size_t cap = 1u << 22;
    inbuf = (char *)malloc(cap);
    {   /* 整块读入（q = 1e5 时约 2.4 MB，通常一次读完） */
        size_t got;
        inlen = 0;
        while ((got = fread(inbuf + inlen, 1, cap - inlen - 1, stdin)) > 0) {
            inlen += got;
            if (inlen + 1 >= cap) { cap <<= 1; inbuf = (char *)realloc(inbuf, cap); }
        }
    }
    inbuf[inlen] = '\0';
    char *p = inbuf;

    int n = nextInt(p), q = nextInt(p);
    if (n <= 0 || q < 0) return 0;
    vector<int> oa(q), ob(q), oy(q);
    vector<char> oc(q);
    for (int i = 0; i < q; i++) {
        while (*p == ' ' || *p == '\n' || *p == '\r') ++p;
        oc[i] = *p++;
        oa[i] = nextInt(p); ob[i] = nextInt(p); oy[i] = nextInt(p);
    }

    for (int x = 1; x <= n; x++) {           /* 位置节点 1..n，权值即 x */
        ++NN; T[NN].sz = 1; T[NN].w = x; T[NN].lp = T[NN].rp = x; T[NN].cl = 1; T[NN].pri = rnd();
    }
    for (ll x = 1; x <= n; x++) ans += x * x;   /* 初始 f(x)=x */

    /* (a,b,y) -> 4 个半边节点：开放寻址哈希表（线性探测 + 墓碑），省掉 map 的每次 malloc */
    HM.init();

    for (int i = 0; i < q; i++) {
        int a = oa[i], b = ob[i], y = oy[i];
        if (oc[i] == '+') {
            int ids[4];
            for (int j = 0; j < 4; j++) {
                ++NN; T[NN].sz = 1; T[NN].pri = rnd(); ids[j] = NN;
            }
            int Ba = ids[0], Aa = ids[1], Bb = ids[2], Ab = ids[3];
            HM.put(pkey(a, b, y), Ba, Aa, Bb, Ab);

            int La, Ua, Lb, Ub;
            getLU(a, y, La, Ua);
            getLU(b, y, Lb, Ub);

            if (La == Ua) openIt(rootOf(La)); else cutEdge(La, Ua);
            if (Lb == Ub) openIt(rootOf(Lb)); else cutEdge(Lb, Ub);

            ll ka = ((ll)a << 32) | (unsigned)y, kb = ((ll)b << 32) | (unsigned)y;
            ++MN; mk[MN] = ka; mv[MN] = pack(Ba, Aa); ml[MN] = mr[MN] = 0; mpri[MN] = mrnd();
            MROOT = mins(MROOT, MN);
            ++MN; mk[MN] = kb; mv[MN] = pack(Bb, Ab); ml[MN] = mr[MN] = 0; mpri[MN] = mrnd();
            MROOT = mins(MROOT, MN);

            int m1 = merge_(Ba, Ab);        /* 序列 [B_a, A_b] */
            int m2 = merge_(Bb, Aa);        /* 序列 [B_b, A_a] */
            joinPaths(La, Ub, m1);
            joinPaths(Lb, Ua, m2);
        } else {
            int Ba, Aa, Bb, Ab;
            HM.get(pkey(a, b, y), Ba, Aa, Bb, Ab);
            HM.del(pkey(a, b, y));

            ll ka = ((ll)a << 32) | (unsigned)y, kb = ((ll)b << 32) | (unsigned)y;
            MROOT = mdel(MROOT, ka);
            MROOT = mdel(MROOT, kb);

            int La, Ua, Lb, Ub;
            getLU(a, y, La, Ua);
            getLU(b, y, Lb, Ub);

            cutEdge(La, Ba); cutEdge(Ab, Ub);
            cutEdge(Lb, Bb); cutEdge(Aa, Ua);

            joinPaths(La, Ua, 0);
            joinPaths(Lb, Ub, 0);
        }
        putLL(ans);
    }
    if (olen) fwrite(obuf, 1, olen, stdout);
    return 0;
}
