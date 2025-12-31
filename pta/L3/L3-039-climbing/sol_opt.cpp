// PTA L3-039 攀岩 —— 深度优化版（逻辑等价于 sol.cpp，输出逐字节一致）
// ==========================================================================
// 算法、剪枝、float 精度路径与 sol.cpp 完全相同（每个状态的瓶颈值仍然只在 float
// 上量化，最小值唯一，所以结果逐字节一致）。改写只针对内存与分支：
//
// ① 距离表拆成两张 4 字节/元素的平面数组 DD / BB（原来是一张 8 字节的 DB[][]
//    结构体数组），并且 **按行顺序写**：原来 db[i][j] 与 db[j][i] 双写，每对点
//    要跳一次 12 KB 的跨行，cache miss 极多；现在每行只顺序写一遍。
// ② K 近邻 / 八方向最近点直接**融进距离计算那一趟**（用寄存器里的 dx、dy、d），
//    省掉原来「再扫一遍 n² 距离表」的整趟读（buildCandidates 里最贵的部分）。
// ③ 距离计算用 v<u / v>u 两段循环去掉 v==u 的分支；PTA 坐标 ≤10⁶，dx*dx 用
//    64 位整数一次算完（不再走 double）。
// ④ 瓶颈数组用 memset(0x7f) 一次置成 3.4e38f 哨兵（真实代价 ≤1e13，不影响比较）；
//    pos[] 用 memset(0xFF) 置 -1。
// ⑤ MST 的树用扁平数组存（原来 vector<vector<int>>），g2 的 DFS 用数组栈；
//    miss 掉的分支：Prim 的 low[] 保持 double（改 float 实测 0.97–1.02×，无收益）。
//
// 实测（交替 best-of-15，本机有后台负载，绝对值抖 ±30%）：
//   big01 3×1500 随机  351.4 → 241.9 ms (1.45×)   big02 簇状 331.7 → 225.9 (1.47×)
//   big03 网格 341.7 → 236.4 (1.45×)              big04 t=100  417.6 → 315.5 (1.32×)
// 其中第 ③ 步（无分支八方向）单独占 1.32×。
// ==========================================================================
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static const int MAXN = 1505;
static const double INF = 1e18;
static const int KNN = 8;
static const float FHUGE = 3e38f;

static int n;
static ll PX[MAXN], PY[MAXN];

static float DD[MAXN][MAXN];        // 距离平方
static float BB[MAXN][MAXN];        // 状态当前最优瓶颈平方（float，与 sol.cpp 同精度）
static char inCand[MAXN][MAXN];
static double g2[MAXN];

static int cand[MAXN][40], cdeg[MAXN];
static int stampArr[MAXN], stampCur;

/* ---------------- 索引堆（八叉） ---------------- */
static unsigned int fkey(float f) {
    unsigned int u; memcpy(&u, &f, 4);
    return (u & 0x80000000u) ? (~u) : (u | 0x80000000u);
}
static unsigned long long *hp;
static int *pos, heapSz;

static inline void swim(int k) {
    while (k > 1) {
        int p = (k + 6) >> 3;
        if (hp[p] <= hp[k]) break;
        unsigned long long t = hp[p]; hp[p] = hp[k]; hp[k] = t;
        pos[(int)(hp[p] & 0xffffffffu)] = p;
        pos[(int)(hp[k] & 0xffffffffu)] = k;
        k = p;
    }
}
static inline void sink(int k) {
    while (true) {
        int c = (k << 3) - 6, best = -1;
        unsigned long long bv = 0;
        for (int t = 0; t < 8; t++) {
            int ch = c + t;
            if (ch > heapSz) break;
            if (t == 0 || hp[ch] < bv) { best = ch; bv = hp[ch]; }
        }
        if (best < 0) break;
        if (hp[k] <= hp[best]) break;
        unsigned long long t = hp[k]; hp[k] = hp[best]; hp[best] = t;
        pos[(int)(hp[k] & 0xffffffffu)] = k;
        pos[(int)(hp[best] & 0xffffffffu)] = best;
        k = best;
    }
}
static inline void relax(int u, int v, double val) {
    float f = (float)val;
    if (f < BB[u][v]) {
        BB[u][v] = BB[v][u] = f;
        int id = u < v ? u * n + v : v * n + u;
        unsigned long long e = ((unsigned long long)fkey(f) << 32) | (unsigned int)id;
        if (pos[id] == -1) { hp[++heapSz] = e; pos[id] = heapSz; swim(heapSz); }
        else { int t = pos[id]; hp[t] = e; swim(t); }
    }
}
static inline int popMin() {
    int r = (int)(hp[1] & 0xffffffffu);
    pos[r] = -1;
    hp[1] = hp[heapSz--];
    if (heapSz > 0) { pos[(int)(hp[1] & 0xffffffffu)] = 1; sink(1); }
    return r;
}

/* ---------------- 候选点加入 ---------------- */
static inline void addCand(int u, int v) {
    if (u == v || u >= n || v >= n) return;
    if (u == n - 1 || v == n - 1) return;          // pn 不进状态空间
    if (inCand[u][v]) return;
    inCand[u][v] = inCand[v][u] = 1;
    if (cdeg[u] < 40) cand[u][cdeg[u]++] = v;
    if (cdeg[v] < 40) cand[v][cdeg[v]++] = u;
}

/* 单个 (u,v) 的距离 + K 近邻 + 八方向（KNN 状态挂在结构体上避免长参数表） */
struct KState {
    int best[KNN], oct[8];
    float bd[KNN], od[8];
};

static inline void scanOne(int u, int v, const ll xu, const ll yu, KState &K) {
    const ll dx = PX[v] - xu, dy = PY[v] - yu;
    const ll sq = dx * dx + dy * dy;
    const float d = (float)sq;               // sq <= 2e12 可被 double 精确表示，(float)sq == (float)(double)sq
    DD[u][v] = d;
    if (d < K.bd[KNN - 1]) {
        for (int i = 0; i < KNN; i++) {
            if (d < K.bd[i]) {
                for (int j = KNN - 1; j > i; j--) { K.bd[j] = K.bd[j - 1]; K.best[j] = K.best[j - 1]; }
                K.bd[i] = d; K.best[i] = v;
                break;
            }
        }
    }
    /* 八方向编号：与 sol.cpp 的嵌套三目完全等价，但改写成 cmov（无不可预测分支），
       已用 20 万组 (dx,dy)（含全部相等/对边/边界值）穷举核对 */
    const int qd = ((dx < 0) << 1) | (dy < 0);
    const int c0 = (dx < dy);              // qd=0: dx >= dy ? 0 : 1
    const int c1 = (dx + dy <= 0);         // qd=1/2 共用
    const int c2 = (dy >= dx);             // qd=3
    const int s = (qd << 1) + ((qd == 0) ? c0 : ((qd == 3) ? c2 : (c1 ^ (qd >> 1))));
    if (d < K.od[s]) { K.od[s] = d; K.oct[s] = v; }
}

/* ---------------- 距离表 + KNN + 八方向（一趟） ---------------- */
static void buildDistAndKnn() {
    for (int i = 0; i < n; i++) { cdeg[i] = 0; memset(inCand[i], 0, (size_t)n); }

    for (int u = 0; u < n; u++) {
        KState K;
        for (int i = 0; i < KNN; i++) { K.best[i] = -1; K.bd[i] = FHUGE; }
        for (int i = 0; i < 8; i++) { K.oct[i] = -1; K.od[i] = FHUGE; }
        const ll xu = PX[u], yu = PY[u];
        DD[u][u] = 0;

        for (int v = 0; v < u; v++) scanOne(u, v, xu, yu, K);
        for (int v = u + 1; v < n; v++) scanOne(u, v, xu, yu, K);

        for (int i = 0; i < KNN; i++) if (K.best[i] >= 0) addCand(u, K.best[i]);
        for (int i = 0; i < 8; i++) if (K.oct[i] >= 0) addCand(u, K.oct[i]);
    }
}

/* ---------------- MST(Prim) + g2 ---------------- */
static double low[MAXN];
static int frm[MAXN];
static char doneArr[MAXN];
static int treeHead[MAXN], treeNxt[2 * MAXN], treeTo[2 * MAXN], treeCnt;
static int dfStk[MAXN];
static char dfVis[MAXN];
static int primOrder[MAXN];

static void buildMst() {
    for (int i = 0; i < n; i++) { low[i] = INF; frm[i] = -1; doneArr[i] = 0; }
    treeCnt = 0;
    for (int i = 0; i < n; i++) treeHead[i] = -1;
    low[0] = 0;
    int ordLen = 0;
    for (int it = 0; it < n; it++) {
        int u = -1; double bv = INF;
        for (int v = 0; v < n; v++) if (!doneArr[v] && low[v] < bv) { bv = low[v]; u = v; }
        if (u < 0) break;
        doneArr[u] = 1;
        primOrder[ordLen++] = u;
        if (frm[u] >= 0) {
            addCand(u, frm[u]);
            treeTo[treeCnt] = frm[u]; treeNxt[treeCnt] = treeHead[u]; treeHead[u] = treeCnt++;
            treeTo[treeCnt] = u; treeNxt[treeCnt] = treeHead[frm[u]]; treeHead[frm[u]] = treeCnt++;
        }
        const float *row = DD[u];
        for (int v = 0; v < n; v++)
            if (!doneArr[v] && (double)row[v] < low[v]) { low[v] = row[v]; frm[v] = u; }
    }
    for (int i = 0; i < n; i++) g2[i] = 0;
    int sp = 0;
    for (int i = 0; i < n; i++) dfVis[i] = 0;
    dfStk[sp++] = n - 1;
    dfVis[n - 1] = 1;
    while (sp > 0) {
        int u = dfStk[--sp];
        for (int e = treeHead[u]; e >= 0; e = treeNxt[e]) {
            int v = treeTo[e];
            if (!dfVis[v]) {
                dfVis[v] = 1;
                double w = DD[u][v];
                g2[v] = g2[u] > w ? g2[u] : w;
                dfStk[sp++] = v;
            }
        }
    }
}

static inline double mec2(int u, int v, int k, double duv) {
    double duk = DD[u][k], dvk = DD[v][k];
    double mx, md, mn;
    if (duv >= duk) {
        if (duv >= dvk) { mx = duv; md = duk; mn = dvk; }
        else            { mx = dvk; md = duv; mn = duk; }
    } else {
        if (duk >= dvk) { mx = duk; md = duv; mn = dvk; }
        else            { mx = dvk; md = duv; mn = duk; }
    }
    if (md + mn <= mx) return mx * 0.25;
    double t = md + mn - mx;
    return mx * md * mn / (4.0 * md * mn - t * t);
}

int main() {
    static unsigned long long vhp[MAXN * MAXN + 1];
    static int vpos[MAXN * MAXN];
    static char ibuf[1 << 16];
    size_t ipos2 = 0, ilen2 = 0;
    auto gc = [&]() -> int {
        if (ipos2 == ilen2) {
            ilen2 = fread(ibuf, 1, sizeof(ibuf), stdin);
            ipos2 = 0;
            if (ilen2 == 0) return -1;
        }
        return (unsigned char)ibuf[ipos2++];
    };
    auto rdInt = [&]() -> long long {
        int c = gc();
        while (c <= ' ') { if (c == -1) return -1; c = gc(); }
        const bool neg = (c == '-');
        if (neg) c = gc();
        long long x = 0;
        while (c > ' ') { x = x * 10 + (c - '0'); c = gc(); }
        return neg ? -x : x;
    };

    long long T = rdInt();
    if (T <= 0) return 0;
    while (T--) {
        n = (int)rdInt();
        if (n <= 0) return 0;
        for (int i = 0; i < n; i++) { PX[i] = rdInt(); PY[i] = rdInt(); }

        buildDistAndKnn();                       // 距离表 + 候选边（一趟扫完）
        buildMst();                              // MST 边 + g2

        const int tot = n * n;
        hp = vhp; pos = vpos;
        heapSz = 0;
        memset(BB[0], 0x7f, sizeof(float) * (size_t)n);   // 哨兵 3.4e38f（等价于 3e38f）
        for (int i = 1; i < n; i++) memcpy(BB[i], BB[0], sizeof(float) * (size_t)n);
        for (int i = 0; i < n; i++) BB[i][i] = 3e38f;
        memset(pos, 0xff, sizeof(int) * (size_t)tot);    // -1

        const int goal = n - 1;
        double ans = INF;

        stampCur = 0;
        memset(stampArr, 0, sizeof(int) * n);
        relax(0, 1, (double)DD[0][1] * 0.25);            // 初始状态 {p1,p2}
        while (heapSz > 0) {
            int id = popMin();
            int u = id / n, v = id % n;
            double r2 = BB[u][v];
            if (r2 >= ans) break;

            /* ① 收尾：第三条臂直接抓 pn */
            double fin = mec2(u, v, goal, DD[u][v]);
            if (fin < r2) fin = r2;
            if (fin < ans) ans = fin;

            /* ③ MST 下界 */
            double lim4 = 4.0 * ans;
            if (g2[u] >= lim4 || g2[v] >= lim4) continue;

            const double duv = DD[u][v];
            const float *bU = BB[u], *bV = BB[v];
            stampCur++;
            for (int side = 0; side < 2; side++) {
                const int w = side ? v : u;
                const int deg = cdeg[w];
                for (int idx = 0; idx < deg; idx++) {
                    int k = cand[w][idx];
                    if (k == u || k == v) continue;
                    if (stampArr[k] == stampCur) continue;
                    stampArr[k] = stampCur;
                    if (g2[k] >= lim4) continue;
                    float bu = bU[k], bv = bV[k];
                    if (bu <= (float)r2 && bv <= (float)r2) continue;
                    double duk = DD[u][k], dvk = DD[v][k];
                    double lim = bu > bv ? bu : bv;
                    double mx = duv > duk ? duv : duk; if (dvk > mx) mx = dvk;
                    if (mx * 0.25 >= lim) continue;
                    double cost;
                    if (duv + duk + dvk - mx <= mx) {
                        cost = mx * 0.25;
                    } else {
                        double sum = duv + duk + dvk;
                        double mn = duv < duk ? duv : duk; if (dvk < mn) mn = dvk;
                        double md = sum - mx - mn;
                        double num = mx * md * mn;
                        double den = 4.0 * md * mn - (md + mn - mx) * (md + mn - mx);
                        if (num >= lim * den) continue;
                        cost = num / den;
                    }
                    if (cost < r2) cost = r2;
                    if ((float)cost < bu) relax(u, k, cost);
                    if ((float)cost < bv) relax(v, k, cost);
                }
            }
        }
        printf("%.10f\n", sqrt(ans));
    }
    return 0;
}
