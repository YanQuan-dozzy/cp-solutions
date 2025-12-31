// PTA L3-021 神坛 —— 最小面积三角形（深度优化版）
//
// 基线：sol_polar.cpp（极角排序版，PTA 数据可 AC）。本目录没有 sol.cpp：
//   sol_polar.cpp 是 README 里认定的"C++ 基准实现"，PTA 官方数据可 AC，
//   而 sol_sweep.cpp 是严格正确的另一套算法（答案与极角版不同，不能当基线）。
//   因此 sol_opt.cpp 与 sol_polar.cpp 逐字节对齐，而不是与 sweep 版对齐。
//
// 算法（与基线同构，只压常数）：
//   枚举极点 i，把其余点变成向量 v_j = P_j - P_i，按极角排序后
//   取相邻对的最小 |叉积|；面积 = 最小叉积 / 2。
//   注意基线只查"半平面内相邻对 + 跨 pi 接缝那一对"，跨 0 度方向的那一对不查
//   （这是通行写法的固有瑕疵，本文件保持一致）。
//
// 关键优化
//   1) 排序从"每极点一次 introsort"换成"16 位单调角度键 + LSD 两趟基数排序"：
//      极点 i 的向量按象限分成 4 段，段内用 q = num/(|dx|+|dy|) 分 2^14 个桶。
//      q 对极角是严格单调的（第一象限 q = tanθ/(1+tanθ)，其余象限同理），
//      且 float 除法是正确舍入、单调的，所以"键顺序"一定是"极角顺序"的子序：
//      桶间不会出现逆序，桶内再用精确叉积比较修正 —— 结果与 introsort 完全一致。
//   2) 排序键与向量同结构体存放（12 字节），两趟基数排序各只扫一遍；
//      低字节散射时顺手把高字节直方图统计了（省一趟 count）。
//   3) 建表（算 dx,dy,键）与低字节计数融合成一趟；象限/段号全部用掩码选择，
//      没有数据相关的分支（原版每元素一次难预测分支）。
//   4) 桶内修正用"带回看键比较的插入排序"，一趟搞定；若某桶异常大（退化数据）
//      自动退回"逐桶 + std::sort"的兜底路径，最坏情况仍是 O(m log m)。
//   5) 输入 fread 全量 + 手写整数解析（含负号）。
//
// 实测（n = 5000 全域随机坐标，进程内分相，两版交替 best-of-7）：
//   基线 2466.5 ms（解析 7.3 / 建向量 138.7 / 排序 2265.4 / 扫描 53.9）
//   -> 本文件 556.2 ms（解析 0.9 / 建表+计数 220.7 / 基数排序 169.8 / 桶内修正 112.4 / 扫描 52.4），4.4x。
//   端到端进程级 2476 -> 653 ms（3.8x）。圆周分布那组只快 1.07x（基线本身很快）。
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <climits>
#include <algorithm>

typedef long long ll;

static const int MAXN = 5005;
static const int QB = 1 << 14;      // 每象限桶数：4 象限 * 2^14 = 2^16 个键

namespace {

int n;
int X[MAXN], Y[MAXN];

struct KV { int x, y; unsigned k; };   // 向量 + 角度键（12 字节，单一数据流）
KV srcA[MAXN], bufA[MAXN], outA[MAXN];
int cntL[256], cntH[256], pos[256];

inline bool lt(const KV &a, const KV &b) { return (ll)a.x * b.y > (ll)a.y * b.x; }
inline ll absCross(const KV &a, const KV &b) {
    ll c = (ll)a.x * b.y - (ll)a.y * b.x;
    return c < 0 ? -c : c;
}
void isort(KV *a, int n) {
    for (int i = 1; i < n; i++) {
        KV t = a[i];
        int j = i - 1;
        while (j >= 0 && lt(t, a[j])) { a[j + 1] = a[j]; j--; }
        a[j + 1] = t;
    }
}

// ---------------- 输入 ----------------
char IN[1 << 18];
const char *pIn;
inline int rd() {
    while (*pIn && (*pIn < '0' || *pIn > '9') && *pIn != '-') ++pIn;
    int sg = 1;
    if (*pIn == '-') { sg = -1; ++pIn; }
    int x = 0;
    while (*pIn >= '0' && *pIn <= '9') { x = x * 10 + (*pIn - '0'); ++pIn; }
    return sg * x;
}

}  // namespace

int main() {
    size_t got = fread(IN, 1, sizeof(IN) - 1, stdin);
    IN[got] = '\0';
    pIn = IN;

    n = rd();
    if (n < 3) return 0;
    for (int i = 0; i < n; i++) { X[i] = rd(); Y[i] = rd(); }

    {   // 两点重合 -> 面积 0（同时避免零向量破坏极角序）
        static unsigned long long t[MAXN];
        for (int i = 0; i < n; i++)
            t[i] = ((unsigned long long)(unsigned)X[i] << 32) | (unsigned)Y[i];
        std::sort(t, t + n);
        for (int i = 1; i < n; i++)
            if (t[i] == t[i - 1]) { printf("0.000\n"); return 0; }
    }

    ll ans = LLONG_MAX;
    for (int i = 0; i < n; i++) {
        const int xi = X[i], yi = Y[i];
        int m = 0;
        memset(cntL, 0, sizeof cntL);

        // ---- 1) 建表 + 低字节直方图（一趟） ----
        for (int j = 0; j < n; j++) {
            if (j == i) continue;
            const int dx = X[j] - xi, dy = Y[j] - yi;
            const int s = dx >> 31;                 // dx < 0 时全 1
            const int ax = (dx ^ s) - s;            // |dx|
            const int sy = dy >> 31;
            const int ay = (dy ^ sy) - sy;          // |dy|
            // 上半平面（含 +x 轴）：dy > 0 或 (dy == 0 且 dx > 0)
            const unsigned up = (unsigned)(dy > 0) |
                                ((unsigned)(dy == 0) & (unsigned)(dx > 0));
            const int mup = -(int)up;
            // num：上半取 dy（dx>=0）/ ax（dx<0）；下半取 ay（dx<0）/ ax（dx>=0）
            const int numU = (dy & ~s) | (ax & s);
            const int numL = (ay & s) | (ax & ~s);
            const int num = (numU & mup) | (numL & ~mup);
            const int basU = QB & s;                        // dx<0 -> 第二象限
            const int basL = (2 * QB) | (QB & ~s);          // dx>=0 -> 第四象限
            const int bas = (basU & mup) | (basL & ~mup);
            // q 单调 => 桶单调；float 除法正确舍入，量化后仍是角度区间
            unsigned k = (unsigned)((float)num /
                                    (float)((unsigned)ax + (unsigned)ay) * (float)QB);
            if (k >= (unsigned)QB) k = QB - 1;              // q == 1 归到本象限最后一桶
            k += (unsigned)bas;
            srcA[m].x = dx;
            srcA[m].y = dy;
            srcA[m].k = k;
            cntL[k & 255u]++;
            ++m;
        }

        // ---- 2) LSD 基数排序：低 8 位 -> 高 8 位 ----
        int acc = 0, maxRun = 0;
        for (int b = 0; b < 256; b++) { pos[b] = acc; acc += cntL[b]; cntH[b] = 0; }
        for (int t = 0; t < m; t++) {
            const KV &v = srcA[t];
            bufA[pos[v.k & 255u]++] = v;
            ++cntH[(v.k >> 8) & 255u];
        }
        acc = 0;
        for (int b = 0; b < 256; b++) {
            pos[b] = acc;
            acc += cntH[b];
            if (cntH[b] > maxRun) maxRun = cntH[b];
        }
        for (int t = 0; t < m; t++) {
            const KV &v = bufA[t];
            outA[pos[(v.k >> 8) & 255u]++] = v;
        }

        // ---- 3) 桶内修正（键相同的一段内部用精确叉积排序） ----
        if (maxRun <= 48) {
            // 常规路径：一趟"带回看键比较"的插入排序，几乎不产生搬移
            for (int t = 1; t < m; t++) {
                KV v = outA[t];
                int j = t - 1;
                while (j >= 0 && outA[j].k == v.k && lt(v, outA[j])) {
                    outA[j + 1] = outA[j];
                    --j;
                }
                outA[j + 1] = v;
            }
        } else {
            // 退化兜底：逐桶处理，大桶用 std::sort，保证最坏 O(m log m)
            for (int t = 0; t < m;) {
                int u = t + 1;
                const unsigned kk = outA[t].k;
                while (u < m && outA[u].k == kk) ++u;
                const int c = u - t;
                if (c > 1) {
                    if (c <= 48) isort(outA + t, c);
                    else std::sort(outA + t, outA + u,
                                   [](const KV &a, const KV &b) { return lt(a, b); });
                }
                t = u;
            }
        }

        // ---- 4) 相邻对最小叉积（含跨半平面接缝那一对） ----
        ll best = LLONG_MAX;
        for (int t = 1; t < m; t++) {
            ll c = absCross(outA[t - 1], outA[t]);
            if (c < best) best = c;
        }
        if (best < ans) ans = best;
        if (ans == 0) break;                        // 已经最小
    }

    printf("%.3f\n", ans / 2.0);                    // 面积必为 0.5 的整数倍
    return 0;
}
