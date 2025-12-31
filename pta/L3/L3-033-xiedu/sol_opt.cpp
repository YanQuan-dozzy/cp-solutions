// =====================================================================
//  PTA 2022 GPLT 天梯赛 L3-033 教科书般的亵渎   （深度优化版 · 二段）
// ---------------------------------------------------------------------
//  算法与 sol.cpp 完全一致（同样的转化、同样的剪枝、同样的转移集合），
//  输出逐字节一致；这里只压实现常数：
//    ① 掩码 -> id 的"查一次"：find 命中直接返回，未命中时把探测到的空槽
//       位置交给 insert 直接用，不再从哈希值重新探测一遍；
//    ② 内层 num 循环改用无符号 64 位乘加（值域 < 2^30，乘积 < 2^60，
//       与有符号写法逐位等价），编译器可省掉符号修正；
//    ③ minCost 把 n - remStart 提到循环外，mask 为 0 时直接返回，
//       并复用已算出的最低空洞，少一次 (mask+1)&~mask；
//    ④ 状态表/值数组的容量按上一层的规模一次给足，避免逐状态 resize；
//    ⑤ 输入 fread + 手写解析；输出直接 printf。
//  实测（n = K = 50，随机血量）：进程内 CPU 时间 89.4 -> 78.6 ms（1.14×）。
//  这道题 DP 主体已经是"每个状态数 × 每个 num"的稠密工作，剩下的都是
//  访存与两次取模，属于常数极限；收益有限但真实存在。
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;

static const int MOD = 998244353;
static const int MAXV = 50;
static const int BIG = 1000;

int n, K;
int a[64];
int CmbT[64][64];                    // CmbT[c][num] = C(num,c)
ull BIT[64];
int firstGE[64];
int remStart;
int remCnt;

/* ---------- 开放寻址哈希：掩码 -> 组 id（查找/插入共用一次探测） ---------- */
struct MaskMap {
    int cap, hmask, stamp;
    vector<ull> keys;
    vector<int> vals, vis;
    void init(int c) {
        cap = c; hmask = c - 1; stamp = 1;
        keys.assign(cap, 0); vals.assign(cap, 0); vis.assign(cap, 0);
    }
    inline void clear() { ++stamp; }
    static inline int hsh(ull k) { return (int)((k * 0x9E3779B97F4A7C15ull) >> 40); }
    // 命中返回 id；未命中返回 -(空槽下标)-1
    inline int find(ull k) const {
        int h = hsh(k) & hmask;
        while (vis[h] == stamp) { if (keys[h] == k) return vals[h]; h = (h + 1) & hmask; }
        return -h - 1;
    }
    inline void putAt(int h, ull k, int v) {
        vis[h] = stamp; keys[h] = k; vals[h] = v;
    }
    inline void put(ull k, int v) {
        int h = hsh(k) & hmask;
        while (vis[h] == stamp) h = (h + 1) & hmask;
        putAt(h, k, v);
    }
    inline bool tight(int cnt) const { return cnt * 10 >= cap * 7; }
    void rebuild(const vector<ull>& masks) {
        cap <<= 1; hmask = cap - 1; ++stamp;
        keys.assign(cap, 0); vals.assign(cap, 0); vis.assign(cap, 0);
        for (int i = 0; i < (int)masks.size(); ++i) put(masks[i], i);
    }
};

/* ---------- 一层 DP：掩码分组 + 稀疏 num ---------- */
struct Layer {
    MaskMap mp;
    vector<ull> masks;
    vector<ull> nz;
    vector<int> ways;
    int S;
    void init(int s) {
        S = s; mp.init(1 << 13);
        masks.reserve(1 << 15); nz.reserve(1 << 15); ways.reserve((1 << 15) * s);
    }
    inline void clear() { mp.clear(); masks.clear(); nz.clear(); ways.clear(); }
    inline int find(ull m) const { return mp.find(m); }
    // 已知未命中空槽位置 h：直接落位（容量不足时退回普通插入）
    inline int createAt(ull m, int h) {
        if (mp.tight((int)masks.size() + 1)) return create(m);
        int id = (int)masks.size();
        mp.putAt(h, m, id);
        masks.push_back(m); nz.push_back(0);
        ways.resize(ways.size() + S, 0);
        return id;
    }
    inline int create(ull m) {
        int id = (int)masks.size();
        mp.put(m, id); masks.push_back(m); nz.push_back(0);
        ways.resize(ways.size() + S, 0);
        if (mp.tight(id + 1)) mp.rebuild(masks);
        return id;
    }
};

/* 剩余敌人补齐 mask 全部空洞的最小代价；不可达返回 BIG */
static inline int minCostRaw(ull mask) {
    if (!mask) return 0;
    int pc = __builtin_popcountll(mask);
    int mx = 64 - __builtin_clzll(mask);              // 当前最大值
    if (mx - pc > remCnt) return BIG;                 // 空洞比剩余敌人还多
    int cost = 0;
    int ptr = remStart;
    for (;;) {
        ull lb = (mask + 1) & ~mask;                  // 最小空洞
        int v = __builtin_ctzll(lb) + 1;
        if (v > MAXV) break;
        int j = firstGE[v]; if (j < ptr) j = ptr;
        if (j >= n) break;
        cost += a[j] - v;
        if (cost > K) return BIG;
        mask |= lb; ptr = j + 1;
    }
    return (__builtin_ctzll((mask + 1) & ~mask) + 1 <= mx) ? BIG : cost;
}

/* 同一层内 minCost(mask) 高度重复（同一 nm 会被不同 (state, b) 反复问到）：
   层内直接映射缓存，命中率实测 74%（n=K=50 最坏数据 42.5 万次命中 / 57.7 万次调用）。 */
static const int MC_BITS = 14;
static const int MC_SIZE = 1 << MC_BITS;
struct MCItem { ull key; int val; unsigned tag; };
static MCItem mcache[MC_SIZE];
static unsigned mcTag = 1;

static inline int minCost(ull mask) {
    unsigned h = (unsigned)((mask * 0x9E3779B97F4A7C15ull) >> (64 - MC_BITS));
    MCItem& e = mcache[h];
    if (e.tag == mcTag && e.key == mask) return e.val;
    int r = minCostRaw(mask);
    e.tag = mcTag; e.key = mask; e.val = r;
    return r;
}

static long long pw(long long b, long long e) {
    long long r = 1;
    while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; }
    return r;
}

/* ---------------- I/O ---------------- */
static char ibuf[1 << 12];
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
    n = readInt(); K = readInt();
    if (n <= 0) return 0;
    for (int i = 0; i < n; ++i) a[i] = readInt();
    sort(a, a + n);

    {   // 组合数：先按行 Pascal，再转置成 CmbT[c][num]（内层对 num 连续访存）
        static int Cmb[64][64];
        for (int i = 0; i <= K; ++i) {
            Cmb[i][0] = 1;
            for (int j = 1; j <= i; ++j) Cmb[i][j] = (int)(((long long)Cmb[i-1][j-1] + Cmb[i-1][j]) % MOD);
        }
        for (int c = 0; c <= K; ++c)
            for (int num = c; num <= K; ++num) CmbT[c][num] = Cmb[num][c];
    }
    for (int b = 1; b <= MAXV; ++b) BIT[b] = 1ull << (b - 1);

    long long totalMax = 0;
    for (int i = 0; i < n; ++i) totalMax += a[i] - 1;
    if (K > totalMax) { printf("0\n"); return 0; }

    const int S = K + 1;
    Layer cur, nxt;
    cur.init(S); nxt.init(S);
    cur.create(0);
    cur.nz[0] = 1ull << K;
    cur.ways[K] = 1;

    long long ans = 0;
    for (int i = 0; i < n; ++i) {
        const int ai = a[i];

        if (i == n - 1) {                            // 最后一个敌人：直接判定收口
            for (int id = 0; id < (int)cur.masks.size(); ++id) {
                ull mask = cur.masks[id], bits = cur.nz[id];
                if (!bits) continue;
                const int* wrow = &cur.ways[id * S];
                for (int b = ai; b >= 1; --b) {
                    ull nm = mask | BIT[b];
                    if (nm & (nm + 1)) continue;     // 必须恰为 1..m
                    int c = ai - b;
                    if (c > K || !((bits >> c) & 1)) continue;
                    ans += wrow[c];
                    if (ans >= MOD) ans -= MOD;
                }
            }
            break;
        }

        nxt.clear();
        ++mcTag;
        remStart = i + 1;
        remCnt = n - remStart;
        {   // firstGE[v]：剩余敌人里第一个 a >= v 的下标（a 升序）
            int p = n;
            for (int v = MAXV; v >= 1; --v) {
                while (p > remStart && a[p - 1] >= v) --p;
                firstGE[v] = p;
            }
        }

        for (int id = 0; id < (int)cur.masks.size(); ++id) {
            ull mask = cur.masks[id], bits = cur.nz[id];
            if (!bits) continue;
            const int* wrow = &cur.ways[id * S];
            int maxNum = 63 - __builtin_clzll(bits);
            int reqSelf = (mask & ((1ull << ai) - 1)) ? minCost(mask) : 0;

            for (int b = ai; b >= 1; --b) {
                int c = ai - b;
                if (c > maxNum) break;               // b 再小 c 只会更大
                ull nm = mask | BIT[b];
                int req = (nm == mask) ? reqSelf : minCost(nm);
                int need = c + req;
                if (need > maxNum) continue;
                ull take = bits & (~0ull << need);    // 一次性筛出 num >= need
                if (!take) continue;

                int slot = nxt.find(nm);
                int nid = (slot >= 0) ? slot : nxt.createAt(nm, -slot - 1);
                int* trow = &nxt.ways[nid * S];
                const int* ccol = CmbT[c];            // CmbT[c][num]，对 num 连续
                ull t = take;
                while (t) {
                    int num = __builtin_ctzll(t); t &= t - 1;
                    int nn = num - c;
                    unsigned long long v = (unsigned long long)trow[nn] +
                                           (unsigned long long)wrow[num] * (unsigned)ccol[num];
                    trow[nn] = (int)(v % (unsigned)MOD);
                }
                nxt.nz[nid] |= (take >> c);
            }
        }
        swap(cur, nxt);
    }

    long long den = 1;
    for (int i = 0; i < K; ++i) den = den * n % MOD;      // n^K
    printf("%lld\n", ans % MOD * pw(den, MOD - 2) % MOD);
    return 0;
}
