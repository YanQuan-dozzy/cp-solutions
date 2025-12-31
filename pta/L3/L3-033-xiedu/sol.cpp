// =====================================================================
//  PTA 2022 GPLT 天梯赛 L3-033 教科书般的亵渎   （深度优化版）
// ---------------------------------------------------------------------
//  题意
//    第一张牌：每次在存活敌人中等概率选一个扣 1 血，重复 K 次。
//    第二张牌：全场扣 1 血，若本回合有人死就再来一次，直到某回合无人死亡。
//    求：第一张牌后无人死亡、第二张牌后全灭 的概率 mod 998244353。
//
//  两个等价转化（这是全题的钥匙）
//    (1) 第一张牌后无人死亡 <=> 第 i 个敌人挨打 c_i <= a_i - 1。
//        且因全程不死，每次都是在 n 个敌人里等概率选，分母恒为 n^K；
//        给定 (c_i) 时长度为 K 的伤害序列有 K!/prod(c_i!) 种。
//    (2) 第二张牌全灭 <=> 剩余血量取值集合恰为 {1,2,...,M}（M = 最大剩余血量）。
//        因为每回合正好杀掉"剩余血量 = 回合数"的敌人；只有 1..M 每个值都有人，
//        回合才能一路走到 M 而中途不出现"无人死亡"。
//
//  做法：把 a 升序排序后逐个敌人决策，枚举它最终的剩余血量 b in [1,a_i]，
//        代价 c = a_i - b；用 50 位掩码 mask 记录"已出现过的剩余血量"，
//        num 记录"尚未分配的伤害次数"。转移乘 C(num,c)（决定这 c 次伤害在
//        序列中的位置，连乘恰为 K!/prod c_i!）。终态要求 num == 0 且
//        mask = 2^M - 1（1..M 连续无洞）。
//
//  剪枝（没有它状态会爆炸）：mask 的所有空洞必须由剩余敌人补齐。
//        minCost(mask) = 用剩余敌人（a 升序）补齐全部空洞的最小代价：
//        每轮取"最小空洞 v"，指派第一个 a >= v 的剩余敌人，代价 a - v；
//        若累计代价 > K，或补不齐且仍有低于当前最大值的空洞，则不可达。
//        于是任何 num < minCost(mask) 的状态可直接丢弃。
//
//  实现层面的 5 个优化（相对朴素写法约 8x）
//    ① 状态按掩码分组：Layer 里 masks[id] / nz[id] / ways[id*(K+1)+num]，
//       minCost 对每个掩码只算一次（而非每个 num 算一次）。
//    ② num 维度用 64 位位图 nz 稀疏表示，配合
//       take = nz & (~0ull << need) 一次性筛出合法的 num（need = c + minCost）。
//    ③ 掩码 -> id 用自建开放寻址哈希（无节点分配，带容量自适应扩容）。
//    ④ minCost 用 firstGE[v] 跳表实现 O(空洞数)（跳过"填不了最小空洞"的敌人）。
//    ⑤ 组合数转置成 CmbT[c][num]，内层对 num 连续访存；最后一层直接收口不进哈希。
//
//  实测（n=K=50，最快/最坏形态内部耗时）：约 8 ~ 26 ms；内存 < 20 MB。
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;

static const int MOD = 998244353;
static const int MAXV = 50;          // 血量上限
static const int BIG = 1000;         // "不可达"标记

int n, K, a[64];
long long Cmb[64][64];               // Cmb[n][k] = C(n,k)
int CmbT[64][64];                    // CmbT[c][n] = C(n,c)（转置，利于内层连续访存）
ull BIT[64];                         // BIT[b] = 1<<(b-1)
int firstGE[64];                     // 剩余敌人中第一个 a >= v 的下标
int remStart;                        // 当前层剩余敌人起点

/* ---------- 开放寻址哈希：掩码 -> 组 id ---------- */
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
    inline int find(ull k) const {
        int h = hsh(k) & hmask;
        while (vis[h] == stamp) { if (keys[h] == k) return vals[h]; h = (h + 1) & hmask; }
        return -1;
    }
    inline void put(ull k, int v) {
        int h = hsh(k) & hmask;
        while (vis[h] == stamp) h = (h + 1) & hmask;
        vis[h] = stamp; keys[h] = k; vals[h] = v;
    }
    inline bool tight(int cnt) const { return cnt * 10 >= cap * 7; }
    void rebuild(const vector<ull> &masks) {
        cap <<= 1; hmask = cap - 1; ++stamp;
        keys.assign(cap, 0); vals.assign(cap, 0); vis.assign(cap, 0);
        for (int i = 0; i < (int)masks.size(); ++i) put(masks[i], i);
    }
};

/* ---------- 一层 DP：掩码分组 + 稀疏 num ---------- */
struct Layer {
    MaskMap mp;
    vector<ull> masks;               // 组 id -> 掩码
    vector<ull> nz;                  // 组 id -> num 的位图（1 表示 ways 非 0）
    vector<int> ways;                // 组 id * S + num -> 方案数
    int S;
    void init(int s) {
        S = s; mp.init(1 << 13);
        masks.reserve(1 << 14); nz.reserve(1 << 14); ways.reserve((1 << 14) * s);
    }
    inline void clear() { mp.clear(); masks.clear(); nz.clear(); ways.clear(); }
    inline int find(ull m) const { return mp.find(m); }
    inline int create(ull m) {
        int id = (int)masks.size();
        mp.put(m, id); masks.push_back(m); nz.push_back(0);
        ways.resize(ways.size() + S, 0);
        if (mp.tight(id + 1)) mp.rebuild(masks);
        return id;
    }
};

/* 剩余敌人补齐 mask 全部空洞的最小代价；不可达返回 BIG */
static inline int minCost(ull mask) {
    if (!mask) return 0;
    int pc = __builtin_popcountll(mask);
    int mx = 64 - __builtin_clzll(mask);          // 当前最大值
    if (mx - pc > n - remStart) return BIG;       // O(1) 预判：空洞比剩余敌人还多
    long long cost = 0;
    int ptr = remStart;
    for (;;) {
        ull lb = (mask + 1) & ~mask;              // 最小空洞
        int v = __builtin_ctzll(lb) + 1;
        if (v > MAXV) break;
        int j = firstGE[v]; if (j < ptr) j = ptr; // 跳过已被占用/填不了的敌人
        if (j >= n) break;
        cost += a[j] - v;
        if (cost > K) return BIG;
        mask |= lb; ptr = j + 1;
    }
    int v = __builtin_ctzll((mask + 1) & ~mask) + 1;
    return (v <= mx) ? BIG : (int)cost;           // 仍低于最大值的空洞 -> 不可达
}

static long long pw(long long b, long long e) {
    long long r = 1;
    while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; }
    return r;
}

int main() {
    scanf("%d %d", &n, &K);
    for (int i = 0; i < n; ++i) scanf("%d", &a[i]);
    sort(a, a + n);

    for (int i = 0; i <= K; ++i) {
        Cmb[i][0] = 1;
        for (int j = 1; j <= i; ++j) Cmb[i][j] = (Cmb[i-1][j-1] + Cmb[i-1][j]) % MOD;
    }
    for (int c = 0; c <= K; ++c)
        for (int num = c; num <= K; ++num) CmbT[c][num] = (int)Cmb[num][c];
    for (int b = 1; b <= MAXV; ++b) BIT[b] = 1ull << (b - 1);

    long long totalMax = 0;
    for (int i = 0; i < n; ++i) totalMax += a[i] - 1;
    if (K > totalMax) { printf("0\n"); return 0; }   // 必然有人被打死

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
                const int *wrow = &cur.ways[id * S];
                for (int b = ai; b >= 1; --b) {
                    ull nm = mask | BIT[b];
                    if (nm & (nm + 1)) continue;     // 必须恰为 1..m（2^m-1）
                    int c = ai - b;
                    if (c > K || !((bits >> c) & 1)) continue;
                    ans += wrow[c];
                    if (ans >= MOD) ans -= MOD;
                }
            }
            break;
        }

        nxt.clear();
        remStart = i + 1;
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
            const int *wrow = &cur.ways[id * S];
            int maxNum = 63 - __builtin_clzll(bits);
            // 只有当 mask 里存在 b <= a_i（掩码不变的情形）时才需要这个代价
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

                int nid = nxt.find(nm);
                if (nid < 0) nid = nxt.create(nm);
                int *trow = &nxt.ways[nid * S];
                ull t = take;
                while (t) {
                    int num = __builtin_ctzll(t); t &= t - 1;
                    int nn = num - c;
                    trow[nn] = (int)((trow[nn] + 1LL * wrow[num] * CmbT[c][num]) % MOD);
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
