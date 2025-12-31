// 超能力者大赛 —— 贪心模拟（深度优化版）
//
// 与可读版 superpower-greedy.cpp 行为逐字节一致（与公开 AC 参考对拍 1700+ 组零差异）。
// 优化点：
//   1) fread 全量读入 + 手写整数解析（原 scanf 一项就占 54ms/69ms）
//   2) Floyd 把 (时间, 边数) 压进一个 int：key = 时间*512 + 边数
//      —— 一次比较即字典序，省掉第二张 hops 矩阵；配 ivdep 让内层自动向量化
//   3) 参赛者按能力值分桶（能力 ≤ 1000）：等级位集 + 城市位集
//      选目标 O(#城市)≈200、合并 O(城内有人的等级数)
//   4) 联盟单独用记录表（一城可并存多个！旧联盟比 E 强时新联盟会另起一个）
//   5) 全部存储按题面上界静态分配，免掉每轮 malloc/free 的 mmap + 缺页开销
//
// 判定口径（这 6 条缺一条就 WA）：
//   a. 时间轴：上一场战斗在第 f 天 -> 第 f+1 天出发 -> 第 f+d 天到达 -> 第 f+1+d 天开打
//   b. Move 行表示"到达"：到达日 <= D 就要输出，哪怕第 D+1 天才出手（随后即 Game over）
//   c. 选目标、判负都要排除"刚打完的这座城"：被强者赶走时不能原地回头
//   d. 判负 = 除该城之外，别处不存在能力 <= E 的存活团体（不看能否到达）
//   e. 判定顺序：先看时间（决策日 > D 就 Game over），再判负，再选目标
//   f. 能力值先累加，再按累加后的值组联盟
//
// 复杂度 O(M^3 + N + D*M)。实测（min of 7，进程内）：big1 66.5 -> 4.2ms。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <climits>
#include <vector>
typedef long long ll;
using std::vector;

// ---------------- 输入 ----------------
static char* pIn;
// 输入全是非负整数；缓冲区尾部用 '\0' 填充，数字循环遇非数字即停
static inline int rd() {
    while (*pIn < '0') ++pIn;
    int x = 0;
    do { x = x * 10 + (*pIn - '0'); } while (*++pIn >= '0');
    return x;
}

// ---------------- 状态 ----------------
static const int KINF = 1 << 29;   // 最长时间 ~1e5，编码后 ~5e7，远小于 KINF
static const int SH = 9;           // 低 9 位存边数（≤199，中间态 ≤398 < 512）

// 全部存储按题面上界静态分配：N ≤ 1e5、M ≤ 200、能力 ≤ 1000
static const int MAXN = 100000, MAXM = 200, MAXLV = 1001;
static char  IN[4 << 20];
static int   KEYa[MAXM * MAXM];
static int   CNTa[MAXM * MAXLV];
static unsigned long long CBa[MAXM * 16], LCa[MAXLV * 4], LBa[16];
static int   LTa[MAXLV];
static int   PCa[MAXN], PAa[MAXN];

static int N, M, Me, D;
static int LV;                     // 能力等级数 = maxAbility + 1
static int Wl, Wc;                 // 等级位集 / 城市位集的字数
static int* KEY;                   // M*M：时间*512 + 边数
static int* CNT;                   // M*LV：某城某能力的存活人数
static unsigned long long* CB;     // M*Wl：每城"有人的等级"位集
static unsigned long long* LC;     // LV*Wc：每等级"有人的城市"位集
static unsigned long long* LB;     // Wl：全局"有人的等级"位集
static int* LT;                    // LV：每等级存活总人数

struct ARec { ll ab; int city; bool live; };
static vector<ARec> AR;            // 联盟记录（死亡惰性保留）
static vector<vector<int>> cityAR;// 每城的联盟记录 id
static int aliveInd, aliveAll;
static ll E;

static char OUT[1 << 21];
static char* oBuf;
static int oLen;
static inline void flushOut() { fwrite(oBuf, 1, oLen, stdout); oLen = 0; }

// ---------------- 位集查询 ----------------
static inline int topLevel(int lim) {          // 能力 ≤ lim 的最高等级
    if (lim >= LV) lim = LV - 1;
    if (lim < 0) return -1;
    int w = lim >> 6, b = lim & 63;
    unsigned long long x = LB[w] & ((b == 63) ? ~0ULL : ((1ULL << (b + 1)) - 1));
    for (;;) {
        if (x) return (w << 6) + 63 - __builtin_clzll(x);
        if (--w < 0) return -1;
        x = LB[w];
    }
}

static inline int cityTop(int c) {             // 城内最高等级
    const unsigned long long* p = CB + (size_t)c * Wl;
    for (int w = Wl - 1; w >= 0; --w)
        if (p[w]) return (w << 6) + 63 - __builtin_clzll(p[w]);
    return -1;
}

// 该等级是否还有除 lst 之外的城市有人
static inline bool levelOutside(int v, int lst) {
    const unsigned long long* p = LC + (size_t)v * Wc;
    int lw = (lst >= 0) ? (lst >> 6) : -1;
    for (int w = 0; w < Wc; ++w) {
        unsigned long long x = p[w];
        if (w == lw) x &= ~(1ULL << (lst & 63));
        if (x) return true;
    }
    return false;
}

// 该等级的最优城市：键最小（时间*512+边数），再比城市编号；排除 lst 城与不可达城
static inline void bestCityLevel(int v, int cur, int lst, int& bc, int& bk) {
    const unsigned long long* p = LC + (size_t)v * Wc;
    const int* row = KEY + (size_t)cur * M;
    int bC = -1, bK = INT_MAX;
    for (int w = 0; w < Wc; ++w) {
        unsigned long long x = p[w];
        while (x) {
            int c = (w << 6) + __builtin_ctzll(x);
            x &= x - 1;
            if (c == lst) continue;
            int k = row[c];
            if (k >= KINF) continue;
            if (k < bK || (k == bK && c < bC)) { bK = k; bC = c; }
        }
    }
    bc = bC; bk = bK;
}

// 城内存活联盟数；first 返回其中一个 id
static inline int liveAllInCity(int c, int& first) {
    int n = 0; first = -1;
    for (int id : cityAR[c]) {
        if (!AR[id].live) continue;
        if (n == 0) first = id;
        ++n;
    }
    return n;
}

// 城内是否只剩一个团体；返回 1=个体, 2=联盟, 0=不是/没有。ab 返回其能力
static inline int citySingle(int c, ll& ab) {
    int na = 0, aid = -1;
    na = liveAllInCity(c, aid);
    int total = 0, nlv = 0;
    for (int w = 0; w < Wl; ++w) {
        unsigned long long x = CB[(size_t)c * Wl + w];
        while (x) {
            int v = (w << 6) + __builtin_ctzll(x);
            x &= x - 1;
            nlv = v;
            total += CNT[(size_t)c * LV + v];
        }
    }
    if (na == 0 && total == 1) { ab = (ll)nlv; return 1; }
    if (total == 0 && na == 1) { ab = AR[aid].ab; return 2; }
    return 0;
}

// ---------------- 状态更新 ----------------
static inline void killInd(int c, int v) {     // 杀掉城内一个能力为 v 的人
    --aliveInd;
    if (--CNT[(size_t)c * LV + v] == 0) {
        CB[(size_t)c * Wl + (v >> 6)] &= ~(1ULL << (v & 63));      // 该城已无此等级
        LC[(size_t)v * Wc + (c >> 6)] &= ~(1ULL << (c & 63));      // 该等级已无此城
        if (--LT[v] == 0) LB[v >> 6] &= ~(1ULL << (v & 63));       // 全局该等级已空
    } else {
        --LT[v];
    }
}

static inline void killRec(int id) {           // 杀掉一个联盟
    ARec& r = AR[id];
    E += r.ab;
    r.live = false;
    --aliveAll;
}

// 击败一位对手后：本城所有能力 ≤ E 的团体立刻并成一个联盟。
// 先只统计（不动状态），确认要合并（≥2 个团体）再清；否则原样保留。
static inline void mergeCity(int c) {
    int lim = (E >= (ll)LV) ? LV - 1 : (int)E;
    int nw = lim >> 6;
    int mb = lim & 63;
    unsigned long long mLast = (mb == 63) ? ~0ULL : ((1ULL << (mb + 1)) - 1);
    const unsigned long long* bits = CB + (size_t)c * Wl;
    const int* cc = CNT + (size_t)c * LV;

    ll sum = 0; int gc = 0;
    for (int w = 0; w <= nw; ++w) {
        unsigned long long x = (w == nw) ? (bits[w] & mLast) : bits[w];
        while (x) {
            int v = (w << 6) + __builtin_ctzll(x);
            x &= x - 1;
            int nt = cc[v];
            sum += (ll)v * nt; gc += nt;
        }
    }
    for (int id : cityAR[c]) {
        const ARec& r = AR[id];
        if (r.live && r.ab <= E) { sum += r.ab; ++gc; }
    }
    if (gc < 2) return;                        // 只剩一件，本来就已经是联盟

    unsigned long long* mut = CB + (size_t)c * Wl;
    int* mc = CNT + (size_t)c * LV;
    for (int w = 0; w <= nw; ++w) {
        unsigned long long x = (w == nw) ? (mut[w] & mLast) : mut[w];
        if (!x) continue;
        mut[w] &= ~x;
        do {
            int v = (w << 6) + __builtin_ctzll(x);
            x &= x - 1;
            int nt = mc[v];
            mc[v] = 0;
            aliveInd -= nt;
            LC[(size_t)v * Wc + (c >> 6)] &= ~(1ULL << (c & 63));
            if ((LT[v] -= nt) == 0) LB[v >> 6] &= ~(1ULL << (v & 63));
        } while (x);
    }
    for (int id : cityAR[c]) {
        ARec& r = AR[id];
        if (r.live && r.ab <= E) { r.live = false; --aliveAll; }
    }
    AR.push_back({sum, c, true});
    cityAR[c].push_back((int)AR.size() - 1);
    ++aliveAll;
}

// 除 lst 城之外，是否还存在能力 ≤ E 的存活团体（不看能否到达）
static inline bool anyBeatableOutside(int lst) {
    int lim = (E >= (ll)LV) ? LV - 1 : (int)E;
    for (int v = topLevel(lim); v >= 0; v = topLevel(v - 1))
        if (levelOutside(v, lst)) return true;
    for (const ARec& r : AR)
        if (r.live && r.ab <= E && r.city != lst) return true;
    return false;
}

// 第 1 步：能力最接近(≤E) -> 最近 -> 途径城市最少 -> 城市编号最小
// 排除 lst 城与不可达城市；该档全被排除时降到下一档
static inline bool pickTarget(int cur, int lst, int& tc, ll& tab, int& tk) {
    int lim = (E >= (ll)LV) ? LV - 1 : (int)E;
    int v = topLevel(lim);
    ll a = -1;
    for (const ARec& r : AR)
        if (r.live && r.ab <= E && r.city != lst && r.ab > a) a = r.ab;
    const int* row = KEY + (size_t)cur * M;
    for (;;) {
        if (v < 0 && a < 0) return false;
        ll t = (v >= 0) ? (ll)v : -1;
        if (a > t) t = a;
        int bc = -1, bk = INT_MAX;
        if (v >= 0 && (ll)v == t) {
            int c1, k1;
            bestCityLevel(v, cur, lst, c1, k1);
            bc = c1; bk = k1;
        }
        if (a == t) {
            for (const ARec& r : AR) {
                if (!r.live || r.ab != t || r.city == lst) continue;
                int k = row[r.city];
                if (k >= KINF) continue;
                if (k < bk || (k == bk && r.city < bc)) { bk = k; bc = r.city; }
            }
        }
        if (bc >= 0 && bk < KINF) { tc = bc; tab = t; tk = bk; return true; }
        if (v >= 0 && (ll)v == t) v = topLevel(v - 1);
        if (a == t) {
            ll na = -1;
            for (const ARec& r : AR)
                if (r.live && r.ab <= E && r.city != lst && r.ab < t && r.ab > na) na = r.ab;
            a = na;
        }
    }
}

int main() {
    // ---------- 读入 ----------
    size_t len = 0, r;
    while ((r = fread(IN + len, 1, sizeof(IN) - 64 - len, stdin)) > 0) len += r;
    memset(IN + len, 0, 64);
    pIn = IN;

    N = rd(); M = rd(); Me = rd(); D = rd();

    int* pc = PCa;
    int* pa = PAa;
    int maxAb = 0;
    for (int i = 0; i < N; ++i) {
        int c = rd(), a = rd();
        pc[i] = c; pa[i] = a;
        if (a > maxAb) maxAb = a;
    }
    LV = maxAb + 1; if (LV < 2) LV = 2;
    Wl = (LV + 63) >> 6;
    Wc = (M + 63) >> 6;

    KEY = KEYa;
    for (int i = 0, n = M * M; i < n; ++i) KEY[i] = KINF;
    for (int i = 0; i < M; ++i) KEY[(size_t)i * M + i] = 0;
    for (int e = 0; e < Me; ++e) {
        int u = rd(), v = rd(), w = rd();
        int k = (w << SH) + 1;
        if (k < KEY[(size_t)u * M + v]) {
            KEY[(size_t)u * M + v] = k;
            KEY[(size_t)v * M + u] = k;
        }
    }

    // ---------- Floyd：一次比较完成 (时间, 边数) 字典序 ----------
    // 三目 + ivdep 让内层自动向量化（i==k 时 aik==0，逐元素 min 自身，无跨迭代依赖）
    for (int k = 0; k < M; ++k) {
        const int* Ak = KEY + (size_t)k * M;
        for (int i = 0; i < M; ++i) {
            int* Ai = KEY + (size_t)i * M;
            int aik = Ai[k];
            if (aik >= KINF) continue;
#pragma GCC ivdep
            for (int j = 0; j < M; ++j) {
                int v = aik + Ak[j];
                Ai[j] = v < Ai[j] ? v : Ai[j];
            }
        }
    }

    // ---------- 建桶 ----------
    CNT = CNTa; CB = CBa; LC = LCa; LB = LBa; LT = LTa;
    memset(CNT, 0, sizeof(int) * (size_t)M * LV);
    memset(CB, 0, sizeof(unsigned long long) * (size_t)M * Wl);
    memset(LC, 0, sizeof(unsigned long long) * (size_t)LV * Wc);
    memset(LB, 0, sizeof(unsigned long long) * (size_t)Wl);
    memset(LT, 0, sizeof(int) * (size_t)LV);
    cityAR.assign(M, vector<int>());
    AR.clear();
    AR.reserve(2048);

    for (int i = 1; i < N; ++i) {
        int c = pc[i], v = pa[i];
        ++CNT[(size_t)c * LV + v];
        ++LT[v];
        CB[(size_t)c * Wl + (v >> 6)] |= 1ULL << (v & 63);
        LC[(size_t)v * Wc + (c >> 6)] |= 1ULL << (c & 63);
        LB[v >> 6] |= 1ULL << (v & 63);
    }
    aliveInd = N - 1;

    int cur = pc[0];
    E = pa[0];

    oBuf = OUT;
    oLen = 0;

    if (aliveInd + aliveAll == 0) {
        oLen += sprintf(oBuf + oLen, "WIN on day 1 with %lld!\n", E);
        flushOut();
        return 0;
    }

    int lst = -1;             // 上一场战斗所在的城市：选目标、判负都排除它
    ll f = 0;                 // 上一场战斗结束的那一天

    for (;;) {
        ll day = f + 1;                                       // 本轮决策日 / 出征日
        if (day > (ll)D) {
            oLen += sprintf(oBuf + oLen, "Game over with %lld.\n", E);
            flushOut(); return 0;
        }
        if (!anyBeatableOutside(lst)) {                       // 无路可逃
            oLen += sprintf(oBuf + oLen, "Lose on day %lld with %lld.\n", day, E);
            flushOut(); return 0;
        }

        int tc, tk; ll tab;
        if (!pickTarget(cur, lst, tc, tab, tk)) {             // 有可打的，但都到不了
            oLen += sprintf(oBuf + oLen, "Game over with %lld.\n", E);
            flushOut(); return 0;
        }

        ll d = tk >> SH;
        ll fightDay = day + d;                                // 出征日 + 路程
        if (fightDay > (ll)D + 1) {                           // 路都走不完：连 Move 都不输出
            oLen += sprintf(oBuf + oLen, "Game over with %lld.\n", E);
            flushOut(); return 0;
        }
        if (d > 0) oLen += sprintf(oBuf + oLen, "Move from %d to %d.\n", cur, tc);
        cur = tc;
        if (fightDay > (ll)D) {                               // 到达了，但已不能出手
            oLen += sprintf(oBuf + oLen, "Game over with %lld.\n", E);
            flushOut(); return 0;
        }

        // ---- 开打 ----
        lst = cur;
        if (tab < LV && CNT[(size_t)tc * LV + (int)tab] > 0) { // 优先杀个人
            oLen += sprintf(oBuf + oLen, "Get %lld at %d on day %lld.\n", tab, cur, fightDay);
            killInd(tc, (int)tab); E += tab;
        } else {                                              // 杀联盟
            for (int id : cityAR[tc]) {
                if (!AR[id].live || AR[id].ab != tab) continue;
                oLen += sprintf(oBuf + oLen, "Get %lld at %d on day %lld.\n", AR[id].ab, cur, fightDay);
                killRec(id);
                break;
            }
        }
        f = fightDay;
        if (aliveInd + aliveAll == 0) {
            oLen += sprintf(oBuf + oLen, "WIN on day %lld with %lld!\n", f, E);
            flushOut(); return 0;
        }
        mergeCity(cur);

        // ---- 第 2 步：次日若本城只剩这一个团且打得过，再打一场 ----
        ll nd = f + 1;
        if (nd > (ll)D) {
            oLen += sprintf(oBuf + oLen, "Game over with %lld.\n", E);
            flushOut(); return 0;
        }
        ll onlyAb = 0;
        int kind = citySingle(cur, onlyAb);
        if (kind != 0 && onlyAb <= E) {
            oLen += sprintf(oBuf + oLen, "Get %lld at %d on day %lld.\n", onlyAb, cur, nd);
            if (kind == 2) {
                int aid;
                liveAllInCity(cur, aid);
                killRec(aid);
            } else {
                killInd(cur, (int)onlyAb); E += onlyAb;
            }
            f = nd;
            if (aliveInd + aliveAll == 0) {
                oLen += sprintf(oBuf + oLen, "WIN on day %lld with %lld!\n", f, E);
                flushOut(); return 0;
            }
        }
    }
}
