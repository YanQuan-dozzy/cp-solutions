// =====================================================================
//  PTA 2024 GPLT 天梯赛 L3-042 污染大亨   （深度优化版）
// ---------------------------------------------------------------------
//  算法与 sol.cpp 完全一致（反向填点 + 同构子树压缩 + 按状态缓存天数向量），
//  只重做实现层：
//    ① 输入 fread 全量 + 手写解析；
//    ② 状态键就是"补 63 到 40 字节的排序字节串"，直接按 5 个 uint64 存取，
//       合并（删一个 gid、并入 tr.h）时就地写到对齐缓冲，省掉 pack40 的
//       两趟 memcpy；递归时把整个键按值传下去，父层不再重新打包；
//    ③ 哈希槽保留完整 40 字节键（逐位比较，哈希只影响速度不影响正确性），
//       但先比 w[0] 再比其余，绝大多数探测一次比较即命中；
//    ④ 每层的天数向量 g[] 用静态深度栈（递归深度 <= 40），不再每个状态
//       申请一次 vector<int>；
//    ⑤ 表容量按实际状态量取 2^15 起（实测 2.4 万状态不触发扩容），
//       工作集从 6 MB 降到 1.5 MB；
//    ⑥ 罚单系数表转置成 pwvT[s][d]，内层 d 循环对 d 连续访存；
//    ⑦ 形状编号与转移聚合改用小数组线性查找（n <= 40，K <= 40）。
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 998244353;
static const int KEYSZ = 40;

int n;
int par_[45], shp[45], sz[45];
vector<int> ch[45];
int K;
int rep[45];
int pwv[45][45];          // pwv[d][s] = c_d^s
int pwvT[45][45];         // pwvT[s][d] = c_d^s（转置，内层连续访问）

static inline ll modpow(ll b, ll e) { ll r = 1 % MOD; b %= MOD; while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; } return r; }

// 一次转移：在当前连通块里选点 u（按 (sz[u], 旁挂形状多重集) 聚合）
struct Trans { int s; int pathLen; int cnt; int nH; unsigned char h[KEYSZ]; };
vector<Trans> trans[45];

/* -------- 平面开放寻址哈希：40 字节键 -> arena 偏移 -------- */
struct Slot { uint64_t w[5]; int32_t off; };      // off == -1 : 空槽
static vector<Slot> tab;
static size_t cap, hmask, cnt;

static inline uint64_t hashk(const uint64_t* w) {
    uint64_t h = w[0] * 0x9e3779b97f4a7c15ULL;
    h = (h ^ w[1]) * 0xbf58476d1ce4e5b9ULL;
    h = (h ^ w[2]) * 0x94d049bb133111ebULL;
    h = (h ^ w[3]) * 0xd6e8feb86659fd93ULL;
    h = (h ^ w[4]) * 0x9e3779b97f4a7c15ULL;
    return h ^ (h >> 32);
}

static void tabInit(size_t c) {
    cap = 1; while (cap < c) cap <<= 1;
    hmask = cap - 1; cnt = 0;
    tab.assign(cap, Slot{{0, 0, 0, 0, 0}, -1});
}

static void tabGrow() {
    vector<Slot> old;
    old.swap(tab);
    cap <<= 1; hmask = cap - 1;
    tab.assign(cap, Slot{{0, 0, 0, 0, 0}, -1});
    for (const Slot& s : old) {
        if (s.off < 0) continue;
        size_t pos = hashk(s.w) & hmask;
        while (tab[pos].off >= 0) pos = (pos + 1) & hmask;
        tab[pos] = s;
    }
}

static inline int tabFind(const uint64_t* w) {          // 槽下标；未命中返回负值
    size_t pos = hashk(w) & hmask;
    while (tab[pos].off >= 0) {
        const Slot& s = tab[pos];
        if (s.w[0] == w[0] && s.w[1] == w[1] && s.w[2] == w[2] && s.w[3] == w[3] && s.w[4] == w[4])
            return (int)pos;
        pos = (pos + 1) & hmask;
    }
    return -(int)pos - 1;
}

static inline void tabInsert(const uint64_t* w, int off) {
    if ((cnt + 1) * 4 >= cap * 3) tabGrow();
    size_t pos = hashk(w) & hmask;
    while (tab[pos].off >= 0) {
        const Slot& s = tab[pos];
        if (s.w[0] == w[0] && s.w[1] == w[1] && s.w[2] == w[2] && s.w[3] == w[3] && s.w[4] == w[4]) return;
        pos = (pos + 1) & hmask;
    }
    tab[pos].off = off;
    for (int i = 0; i < 5; ++i) tab[pos].w[i] = w[i];
    ++cnt;
}

union KeyBuf { uint64_t w[5]; unsigned char b[KEYSZ]; };   // 40 字节键的双视角

/* -------- 值存储：所有状态的天数向量连续放 -------- */
static vector<int> arena;
static int gbuf[41][41];                 // 每层递归一份天数向量

// G(state,d)= 用 state 描述的可用森林从第 d 天倒着填到第 1 天的加权和，G(·,0)=1
static int solve(const uint64_t* w, int L, int tot, int dep) {
    int idx = tabFind(w);
    if (idx >= 0) return tab[idx].off;

    int len = (tot < n ? tot : n) + 1;
    int off;
    if (len == 1) {                       // tot == 0：空森林
        off = (int)arena.size();
        arena.push_back(1);
    } else {
        const unsigned char* st = (const unsigned char*)w;   // 键就是补 63 的排序字节串
        int* g = gbuf[dep];
        memset(g, 0, sizeof(int) * len);
        g[0] = 1;
        int i = 0;
        while (i < L) {
            int gid = st[i];
            int j = i; while (j < L && st[j] == gid) ++j;
            int m = j - i;                // 该形状还有几份可用
            for (const Trans& tr : trans[gid]) {
                // 新状态 = (state 去掉第 i 份) 并入 tr.h，两者都有序 -> 归并
                // 新状态 = (state 去掉第 i 份) 并入 tr.h；前缀直接 memcpy，
                // 之后只剩两段有序序列的归并（不再每字节判 a==i）
                KeyBuf nb;                      // union：同一块内存既能按字节写也能按 64 位读
                unsigned char* bp = nb.b;
                const int nh = tr.nH;
                int len2 = 0, a = 0, b = 0;
                // 归并 st（跳过被消费的第 i 份）与 tr.h；两段拆分后每个元素不再判 a==i
                while (a < i && b < nh) bp[len2++] = (unsigned char)(st[a] <= tr.h[b] ? st[a++] : tr.h[b++]);
                while (a < i) bp[len2++] = st[a++];
                a = i + 1;
                while (a < L && b < nh) bp[len2++] = (unsigned char)(st[a] <= tr.h[b] ? st[a++] : tr.h[b++]);
                while (a < L) bp[len2++] = st[a++];
                while (b < nh) bp[len2++] = tr.h[b++];
                {   // 补 63 到 40 字节：先补到 8 字节对齐，再按 64 位整字写
                    int t = len2;
                    while (t < KEYSZ && (t & 7)) bp[t++] = 63;
                    const uint64_t pat = 0x3F3F3F3F3F3F3F3FULL;
                    while (t < KEYSZ) { memcpy(bp + t, &pat, 8); t += 8; }
                }

                int tot2 = tot - tr.pathLen;
                int off2 = solve(nb.w, len2, tot2, dep + 1);
                int len2v = (tot2 < n ? tot2 : n) + 1;
                ll coef = (ll)m * tr.cnt % MOD;
                int upto = len - 1 < len2v ? len - 1 : len2v;
                const int* pv = &arena[off2];
                const int* cp = pwvT[tr.s];
                for (int d = 1; d <= upto; ++d) {
                    ll add = coef * cp[d] % MOD * pv[d - 1] % MOD;
                    int nv = g[d] + (int)add;
                    if (nv >= MOD) nv -= MOD;
                    g[d] = nv;
                }
            }
            i = j;
        }
        off = (int)arena.size();
        arena.insert(arena.end(), g, g + len);
    }
    tabInsert(w, off);
    return off;
}

/* -------- I/O -------- */
static char ibuf[1 << 16];
static char* ip = ibuf; static char* iend = ibuf;
static inline int gc() {
    if (ip == iend) {
        iend = ibuf + fread(ibuf, 1, sizeof(ibuf), stdin);
        ip = ibuf;
        if (ip == iend) return -1;
    }
    return *ip++;
}
static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    int sgn = 1;
    if (c == '-') { sgn = -1; c = gc(); }
    int v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    return v * sgn;
}

int main() {
    n = readInt();
    if (n <= 0) { puts("0"); return 0; }
    for (int i = 2; i <= n; ++i) { int p = readInt(); par_[i] = p; ch[p].push_back(i); }
    static int c[45];
    for (int i = 1; i <= n; ++i) c[i] = readInt();

    // 子树大小（父编号 < 子编号，逆序即可）
    for (int i = 1; i <= n; ++i) sz[i] = 1;
    for (int i = n; i >= 2; --i) sz[par_[i]] += sz[i];

    // 同构子树编号：孩子形状列表排序后作为键，小数组线性查找
    {
        static int keybuf[45][45];
        static int keylen[45];
        for (int i = n; i >= 1; --i) {
            int L = (int)ch[i].size();
            for (int t = 0; t < L; ++t) keybuf[i][t] = shp[ch[i][t]];
            sort(keybuf[i], keybuf[i] + L);
            keylen[i] = L;
            int id = -1;
            for (int g = 0; g < K; ++g) {
                if (keylen[rep[g]] != L) continue;
                if (memcmp(keybuf[rep[g]], keybuf[i], sizeof(int) * L) == 0) { id = g; break; }
            }
            if (id < 0) { id = K++; rep[id] = i; }
            shp[i] = id;
        }
    }

    for (int d = 1; d <= n; ++d)
        for (int s = 0; s <= n; ++s) pwv[d][s] = pwvT[s][d] = (int)modpow(c[d] % MOD, s);

    // 每个形状的聚合转移
    {
        static int token[45];
        int tk = 0;
        static int nodes[45];
        static int pathbuf[45], hbuf[45];
        for (int g = 0; g < K; ++g) {
            int r = rep[g];
            int nn = 0;
            { int stk[45], sp = 0; stk[sp++] = r; while (sp) { int u = stk[--sp]; nodes[nn++] = u; for (int v : ch[u]) stk[sp++] = v; } }
            int ntr = 0;
            static int asz[45], acnt[45], anH[45];
            static int ah[45][45];
            for (int t2 = 0; t2 < nn; ++t2) {
                int u = nodes[t2];
                int pl = 0, x = u;
                while (true) { pathbuf[pl++] = x; if (x == r) break; x = par_[x]; }
                ++tk;
                for (int t = 0; t < pl; ++t) token[pathbuf[t]] = tk;
                int nh = 0;
                for (int t = 0; t < pl; ++t) {
                    int p = pathbuf[t];
                    for (int v : ch[p]) if (token[v] != tk) hbuf[nh++] = shp[v];
                }
                sort(hbuf, hbuf + nh);
                int s = sz[u];
                int id = -1;
                for (int q = 0; q < ntr; ++q)
                    if (asz[q] == s && anH[q] == nh && memcmp(ah[q], hbuf, sizeof(int) * nh) == 0) { id = q; break; }
                if (id < 0) {
                    id = ntr++;
                    asz[id] = s; anH[id] = nh; acnt[id] = 0;
                    for (int t = 0; t < nh; ++t) ah[id][t] = hbuf[t];
                }
                ++acnt[id];
            }
            trans[g].resize(ntr);
            for (int q = 0; q < ntr; ++q) {
                Trans& tr = trans[g][q];
                tr.s = asz[q]; tr.cnt = acnt[q]; tr.nH = anH[q];
                int hsum = 0;
                for (int t = 0; t < anH[q]; ++t) hsum += sz[rep[ah[q][t]]];
                tr.pathLen = sz[r] - hsum;
                for (int t = 0; t < anH[q]; ++t) tr.h[t] = (unsigned char)ah[q][t];
            }
        }
    }

    tabInit(1 << 15);
    arena.reserve(1 << 20);

    // 初始可用森林 = 根的孩子子树（根永远最后选）
    uint64_t S0[5]; int L0 = 0, tot0 = 0;
    {
        unsigned char b0[KEYSZ];
        int v[45], nv = 0;
        for (int x : ch[1]) v[nv++] = shp[x];
        sort(v, v + nv);
        L0 = nv;
        for (int i = 0; i < L0; ++i) b0[i] = (unsigned char)v[i];
        for (int t = L0; t < KEYSZ; ++t) b0[t] = 63;
        memcpy(S0, b0, KEYSZ);
        for (int i = 0; i < nv; ++i) tot0 += sz[rep[v[i]]];
    }

    int off0 = solve(S0, L0, tot0, 0);
    ll ans = 0;
    int lim = (tot0 < n ? tot0 : n) + 1;
    for (int k = 1; k <= n; ++k) {              // 根在第 k 天被选，罚单系数 c_k^n
        int d = k - 1;
        if (d < lim) ans = (ans + (ll)pwv[k][n] * arena[off0 + d]) % MOD;
    }
    printf("%lld\n", ans % MOD);
    return 0;
}
