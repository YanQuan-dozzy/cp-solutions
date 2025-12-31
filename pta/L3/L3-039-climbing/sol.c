#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdint.h>

/* L3-039 攀岩 —— 与 sol.cpp 完全同算法（float 精度路径逐位照搬） */

#define MAXN 1505
#define KNN 8

static int n;
static long long PX[MAXN], PY[MAXN];

static float dmat[MAXN][MAXN];
static float bmat[MAXN][MAXN];
static char inCand[MAXN][MAXN];
static double g2[MAXN];

static int cand[MAXN][40], cdeg[MAXN];
static int stampArr[MAXN], stampCur;

static unsigned long long *hp;
static int *pos, heapSz;

static unsigned int fkey(float f)
{
    unsigned int u;
    memcpy(&u, &f, 4);
    return (u & 0x80000000u) ? (~u) : (u | 0x80000000u);
}

static void swim(int k)
{
    while (k > 1) {
        int p = k >> 1;
        if (hp[p] <= hp[k]) break;
        unsigned long long t = hp[p]; hp[p] = hp[k]; hp[k] = t;
        pos[(int)(hp[p] & 0xffffffffu)] = p;
        pos[(int)(hp[k] & 0xffffffffu)] = k;
        k = p;
    }
}

static void sink(int k)
{
    for (;;) {
        int l = k << 1;
        if (l > heapSz) break;
        int best = l;
        if (l + 1 <= heapSz && hp[l + 1] < hp[l]) best = l + 1;
        if (hp[k] <= hp[best]) break;
        unsigned long long t = hp[k]; hp[k] = hp[best]; hp[best] = t;
        pos[(int)(hp[k] & 0xffffffffu)] = k;
        pos[(int)(hp[best] & 0xffffffffu)] = best;
        k = best;
    }
}

static void relax(int u, int v, double val)
{
    float f = (float)val;
    if (f < bmat[u][v]) {
        bmat[u][v] = bmat[v][u] = f;
        int id = u < v ? u * n + v : v * n + u;
        unsigned long long e = ((unsigned long long)fkey(f) << 32) | (unsigned int)id;
        if (pos[id] == -1) { hp[++heapSz] = e; pos[id] = heapSz; swim(heapSz); }
        else { int t = pos[id]; hp[t] = e; swim(t); }
    }
}

static int popMin(void)
{
    int r = (int)(hp[1] & 0xffffffffu);
    pos[r] = -1;
    hp[1] = hp[heapSz--];
    if (heapSz > 0) { pos[(int)(hp[1] & 0xffffffffu)] = 1; sink(1); }
    return r;
}

static void addCand(int u, int v)
{
    if (u == v || u >= n || v >= n) return;
    if (u == n - 1 || v == n - 1) return;
    if (inCand[u][v]) return;
    inCand[u][v] = inCand[v][u] = 1;
    if (cdeg[u] < 40) cand[u][cdeg[u]++] = v;
    if (cdeg[v] < 40) cand[v][cdeg[v]++] = u;
}

/* MST 邻接 */
static int mstHead[MAXN], mstTo[2 * MAXN], mstNext[2 * MAXN], mstCnt;
static void mstAdd(int u, int v)
{
    mstTo[mstCnt] = v; mstNext[mstCnt] = mstHead[u]; mstHead[u] = mstCnt++;
    mstTo[mstCnt] = u; mstNext[mstCnt] = mstHead[v]; mstHead[v] = mstCnt++;
}

static void buildCandidates(void)
{
    for (int i = 0; i < n; i++) { cdeg[i] = 0; memset(inCand[i], 0, (size_t)n); }

    for (int u = 0; u < n; u++) {
        int best[KNN], oct[8];
        float bd[KNN], od[8];
        for (int i = 0; i < KNN; i++) { best[i] = -1; bd[i] = 3e38f; }
        for (int i = 0; i < 8; i++) { oct[i] = -1; od[i] = 3e38f; }

        for (int v = 0; v < n; v++) {
            if (v == u) continue;
            float d = dmat[u][v];
            if (d < bd[KNN - 1])
                for (int i = 0; i < KNN; i++) {
                    if (d < bd[i]) {
                        for (int j = KNN - 1; j > i; j--) { bd[j] = bd[j - 1]; best[j] = best[j - 1]; }
                        bd[i] = d; best[i] = v;
                        break;
                    }
                }
            long long dx = PX[v] - PX[u], dy = PY[v] - PY[u];
            int s;
            if (dx >= 0) s = (dy >= 0) ? (dx >= dy ? 0 : 1) : (-dy >= dx ? 3 : 2);
            else         s = (dy >= 0) ? (-dx >= dy ? 4 : 5) : (dy >= dx ? 7 : 6);
            if (d < od[s]) { od[s] = d; oct[s] = v; }
        }
        for (int i = 0; i < KNN; i++) if (best[i] >= 0) addCand(u, best[i]);
        for (int i = 0; i < 8; i++) if (oct[i] >= 0) addCand(u, oct[i]);
    }

    /* MST(Prim) */
    static double low[MAXN];
    static int frm[MAXN];
    static char done[MAXN];
    for (int i = 0; i < n; i++) { low[i] = 1e18; frm[i] = -1; done[i] = 0; }
    mstCnt = 0;
    for (int i = 0; i < n; i++) mstHead[i] = -1;
    low[0] = 0;
    for (int it = 0; it < n; it++) {
        int u = -1; double bv = 1e18;
        for (int v = 0; v < n; v++) if (!done[v] && low[v] < bv) { bv = low[v]; u = v; }
        if (u < 0) break;
        done[u] = 1;
        if (frm[u] >= 0) { addCand(u, frm[u]); mstAdd(u, frm[u]); }
        const float *row = dmat[u];
        for (int v = 0; v < n; v++) if (!done[v] && row[v] < low[v]) { low[v] = row[v]; frm[v] = u; }
    }
    for (int i = 0; i < n; i++) g2[i] = 0;
    {
        static int stk[MAXN];
        static char vis[MAXN];
        for (int i = 0; i < n; i++) vis[i] = 0;
        int top = 0;
        vis[n - 1] = 1;
        stk[top++] = n - 1;
        while (top) {
            int u = stk[--top];
            for (int e = mstHead[u]; e != -1; e = mstNext[e]) {
                int v = mstTo[e];
                if (!vis[v]) {
                    vis[v] = 1;
                    double w = dmat[u][v];
                    g2[v] = g2[u] > w ? g2[u] : w;
                    stk[top++] = v;
                }
            }
        }
    }
}

static double mec2(int u, int v, int k, double duv)
{
    double duk = dmat[u][k], dvk = dmat[v][k];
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

int main(void)
{
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        if (scanf("%d", &n) != 1) return 0;
        for (int i = 0; i < n; i++) scanf("%lld %lld", &PX[i], &PY[i]);

        for (int i = 0; i < n; i++) {
            dmat[i][i] = 0; bmat[i][i] = 3e38f;
            for (int j = i + 1; j < n; j++) {
                long long dx = PX[i] - PX[j], dy = PY[i] - PY[j];
                float d2f = (float)((double)dx * dx + (double)dy * dy);
                dmat[i][j] = dmat[j][i] = d2f;
                bmat[i][j] = bmat[j][i] = 3e38f;
            }
        }
        buildCandidates();

        static unsigned long long vhp[MAXN * MAXN + 1];
        static int vpos[MAXN * MAXN];
        hp = vhp; pos = vpos;
        heapSz = 0;
        int tot = n * n;
        for (int i = 0; i < tot; i++) pos[i] = -1;

        const int goal = n - 1;
        double ans = 1e18;

        memset(stampArr, 0, sizeof(int) * n);
        stampCur = 0;
        relax(0, 1, (double)dmat[0][1] * 0.25);
        while (heapSz > 0) {
            int id = popMin();
            int u = id / n, v = id % n;
            double r2 = bmat[u][v];
            if (r2 >= ans) break;

            double fin = mec2(u, v, goal, bmat[u][v]);
            if (fin < r2) fin = r2;
            if (fin < ans) ans = fin;

            double lim4 = 4.0 * ans;
            if (g2[u] >= lim4 || g2[v] >= lim4) continue;

            const double duv = dmat[u][v];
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
                    float bu = bmat[u][k], bv = bmat[v][k];
                    if (bu <= (float)r2 && bv <= (float)r2) continue;
                    double duk = dmat[u][k], dvk = dmat[v][k];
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
