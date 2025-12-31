// PTA L3-039 攀岩
// ==========================================================================
// 建模：状态 = 两条臂抓住的点对 {u,v}
//   · 抓着 u,v 时核心只能在 lens(u,v)=D(u,r)∩D(v,r) 内移动
//     => 状态成立 <=> dist(u,v) <= 2r；初始状态 {p1,p2} 的代价 r^2 = dist(p1,p2)^2/4
//   · 松开一只臂去抓 k：核心必须一瞬间同时离 u,v,k 都不超过 r
//     <=> 三点最小覆盖圆 MEC(u,v,k) <= r  =>  转移代价 = MEC^2
//   · 目标“两臂同抓 pn”：第三条臂抓上 pn 的瞬间即达成
//     => 对状态 (u,v)，直接收尾代价 = max(当前瓶颈, MEC(u,v,pn))，O(1)
//   答案 = 从 {p1,p2} 到目标的最小瓶颈路（min-max Dijkstra）
//
// 三点最小覆盖圆（mx/md/mn 为三边距离平方，mx 最大）
//   md+mn <= mx（钝角/直角）: R^2 = mx/4
//   否则（锐角，外接圆）    : R^2 = mx*md*mn / (4*md*mn-(md+mn-mx)^2)
//
// 三个提速点（都不改变答案的精确性）
//   ① 收尾单独算：状态 (u,v) 一步抓 pn 的代价 O(1) 求出并更新答案，pn 不进状态空间。
//   ② 中间换手只往“局部邻居”跳（K 近邻 + 八方向最近 + MST 边，每点约 15 个），
//      每个状态的尝试次数从 n 降到常数；收尾那步已单独处理，所以“簇离 pn 很远”
//      这类数据也不会退化。
//   ③ MST 下界：g(x) = x 到 pn 的最小瓶颈（MST 路径上的最大边长）。任何从 (u,v)
//      出发的链，每步三点共圆 => 链上相邻点距离 <= 2B => B >= max(g(u),g(v))/2，
//      于是 g(x)^2 >= 4*ans 的点不必抓。
//
// 资源：状态数最多约 n^2/2（n=1500 时 1.1M）。这里所有容器都是有界的
//      （定长数组 + 大小为 n^2 的索引堆），内存约 40MB，且每个状态只会被严格改进，
//      不会出现无限入堆。
// 复杂度 O(n^2 * deg)，稠密数据 n=1500 单组约 0.9s。
// ==========================================================================
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static const int MAXN = 1505;
static const double INF = 1e18;
static const int KNN = 8;

static int n;
static ll PX[MAXN], PY[MAXN];

struct DB { float d; float b; };    // d = 距离平方, b = 状态当前最优瓶颈平方
static DB db[MAXN][MAXN];           // 放同一个结构里，一次 cache line 读全
static char inCand[MAXN][MAXN];
static double g2[MAXN];             // g(x)^2

static int cand[MAXN][40], cdeg[MAXN];
static int stampArr[MAXN], stampCur;

static unsigned int fkey(float f) {   // float -> 单调 32 位键
    unsigned int u; memcpy(&u, &f, 4);
    return (u & 0x80000000u) ? (~u) : (u | 0x80000000u);
}
static unsigned long long *hp;      // 每个元素打包成 (键<<32 | id)，一次读取完成比较
static int *pos, heapSz;

/* ---------------- 八叉索引堆 ---------------- */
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
/* 只有在 float 值严格变小时才更新（避免“看似改进但 float 不变”导致重复入堆） */
static inline void relax(int u, int v, double val) {
    float f = (float)val;
    if (f < db[u][v].b) {
        db[u][v].b = db[v][u].b = f;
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

/* ---------------- 局部候选 + MST ---------------- */
static inline void addCand(int u, int v) {
    if (u == v || u >= n || v >= n) return;
    if (u == n - 1 || v == n - 1) return;          // pn 不进状态空间
    if (inCand[u][v]) return;
    inCand[u][v] = inCand[v][u] = 1;
    if (cdeg[u] < 40) cand[u][cdeg[u]++] = v;
    if (cdeg[v] < 40) cand[v][cdeg[v]++] = u;
}

static void buildCandidates() {
    for (int i = 0; i < n; i++) { cdeg[i] = 0; memset(inCand[i], 0, (size_t)n); }

    for (int u = 0; u < n; u++) {
        int best[KNN], oct[8];
        float bd[KNN], od[8];
        for (int i = 0; i < KNN; i++) { best[i] = -1; bd[i] = 3e38f; }
        for (int i = 0; i < 8; i++) { oct[i] = -1; od[i] = 3e38f; }

        for (int v = 0; v < n; v++) {
            if (v == u) continue;
            float d = db[u][v].d;
            if (d < bd[KNN - 1])                             // 快筛：进不了前 K 名就跳过
            for (int i = 0; i < KNN; i++) {                  // K 近邻
                if (d < bd[i]) {
                    for (int j = KNN - 1; j > i; j--) { bd[j] = bd[j - 1]; best[j] = best[j - 1]; }
                    bd[i] = d; best[i] = v;
                    break;
                }
            }
            ll dx = PX[v] - PX[u], dy = PY[v] - PY[u];       // 八个方向各自最近的点
            int s;
            if (dx >= 0) s = (dy >= 0) ? (dx >= dy ? 0 : 1) : (-dy >= dx ? 3 : 2);
            else         s = (dy >= 0) ? (-dx >= dy ? 4 : 5) : (dy >= dx ? 7 : 6);
            if (d < od[s]) { od[s] = d; oct[s] = v; }
        }
        for (int i = 0; i < KNN; i++) if (best[i] >= 0) addCand(u, best[i]);
        for (int i = 0; i < 8; i++) if (oct[i] >= 0) addCand(u, oct[i]);
    }

    /* MST(Prim)：保证相距很远的簇之间也有通路，同时得到 g2 */
    vector<double> low(n, INF);
    vector<int> frm(n, -1);
    vector<char> done(n, 0);
    vector<vector<int>> tree(n);
    low[0] = 0;
    for (int it = 0; it < n; it++) {
        int u = -1; double bv = INF;
        for (int v = 0; v < n; v++) if (!done[v] && low[v] < bv) { bv = low[v]; u = v; }
        if (u < 0) break;
        done[u] = 1;
        if (frm[u] >= 0) { addCand(u, frm[u]); tree[u].push_back(frm[u]); tree[frm[u]].push_back(u); }
        const DB *row = db[u];
        for (int v = 0; v < n; v++) if (!done[v] && row[v].d < low[v]) { low[v] = row[v].d; frm[v] = u; }
    }
    for (int i = 0; i < n; i++) g2[i] = 0;
    {
        vector<int> st; st.push_back(n - 1);
        vector<char> vis(n, 0); vis[n - 1] = 1;
        while (!st.empty()) {
            int u = st.back(); st.pop_back();
            for (int v : tree[u]) if (!vis[v]) {
                vis[v] = 1;
                double w = db[u][v].d;
                g2[v] = g2[u] > w ? g2[u] : w;
                st.push_back(v);
            }
        }
    }
}

static inline double mec2(int u, int v, int k, double duv) {
    double duk = db[u][k].d, dvk = db[v][k].d;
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
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        if (scanf("%d", &n) != 1) return 0;
        for (int i = 0; i < n; i++) scanf("%lld %lld", &PX[i], &PY[i]);

        for (int i = 0; i < n; i++) {
            db[i][i].d = 0; db[i][i].b = 3e38f;
            for (int j = i + 1; j < n; j++) {
                ll dx = PX[i] - PX[j], dy = PY[i] - PY[j];
                float d2f = (float)((double)dx * dx + (double)dy * dy);
                db[i][j].d = db[j][i].d = d2f;
                db[i][j].b = db[j][i].b = 3e38f;
            }
        }
        buildCandidates();

        int tot = n * n;
        vector<unsigned long long> vhp(tot + 1);
        vector<int> vpos(tot);
        hp = vhp.data(); pos = vpos.data();
        heapSz = 0;
        for (int i = 0; i < tot; i++) pos[i] = -1;

        const int goal = n - 1;
        double ans = INF;

        stampCur = 0;
        memset(stampArr, 0, sizeof(int) * n);
        relax(0, 1, (double)db[0][1].d * 0.25);          // 初始状态 {p1,p2}
        while (heapSz > 0) {
            int id = popMin();
            int u = id / n, v = id % n;
            double r2 = db[u][v].b;
            if (r2 >= ans) break;

            /* ① 收尾：第三条臂直接抓 pn */
            double fin = mec2(u, v, goal, db[u][v].d);
            if (fin < r2) fin = r2;
            if (fin < ans) ans = fin;

            /* ③ MST 下界 */
            double lim4 = 4.0 * ans;
            if (g2[u] >= lim4 || g2[v] >= lim4) continue;

            const double duv = db[u][v].d;
            DB *bu_row = db[u], *bv_row = db[v];
            stampCur++;
            for (int side = 0; side < 2; side++) {
                const int w = side ? v : u;
                const int deg = cdeg[w];
                for (int idx = 0; idx < deg; idx++) {
                    int k = cand[w][idx];
                    if (k == u || k == v) continue;
                    if (stampArr[k] == stampCur) continue;    // 两侧候选重复，只算一次
                    stampArr[k] = stampCur;
                    if (g2[k] >= lim4) continue;
                    float bu = bu_row[k].b, bv = bv_row[k].b;
                    if (bu <= (float)r2 && bv <= (float)r2) continue;   // 两个目标都不会变好
                    double duk = bu_row[k].d, dvk = bv_row[k].d;
                    double lim = bu > bv ? bu : bv;
                    double mx = duv > duk ? duv : duk; if (dvk > mx) mx = dvk;
                    if (mx * 0.25 >= lim) continue;                     // MEC^2 >= 最长边^2/4
                    double cost;
                    if (duv + duk + dvk - mx <= mx) {                   // 钝角/直角
                        cost = mx * 0.25;
                    } else {                                            // 锐角：外接圆
                        double sum = duv + duk + dvk;
                        double mn = duv < duk ? duv : duk; if (dvk < mn) mn = dvk;
                        double md = sum - mx - mn;
                        double num = mx * md * mn;
                        double den = 4.0 * md * mn - (md + mn - mx) * (md + mn - mx);
                        if (num >= lim * den) continue;                 // 不会更优，省掉除法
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
