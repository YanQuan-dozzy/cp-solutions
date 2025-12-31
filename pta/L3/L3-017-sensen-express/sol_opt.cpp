// 森森快递 —— 右端点贪心 + 线段树（深度优化版）
//
// 与 sol.cpp 逐字节一致（同一贪心序、同一"区间取 min 再整体减"的语义），优化点：
//   1) scanf 换 fread 全量读入 + 手写整数解析 —— 原版 3×10^5 个数要 153 ms，占七成以上；
//   2) std::sort(按 (r,l)) 换成两趟稳定计数排序（键 < N ≤ 10^5）：12.2 ms -> 3.7 ms；
//   3) 递归懒标记线段树换自底向上迭代版：省掉递归调用与每层 push 的函数开销；
//   4) 把"区间取 min"和"区间整体减 min"合并成一趟：两次遍历共用同一批边界节点、
//      同一次自顶向下 push 和自底向上 pull，遍历量减半；
//   5) 全部静态数组，免掉 vector 分配。
//
// 复杂度不变 O((N + Q) log N)。进程内分相实测（N = Q = 10^5）：208.2 -> 37.9 ms（5.5x）。
#include <cstdio>
#include <cstring>
#include <climits>

typedef long long ll;

static const int MAXN = 100000;      // 城市数上界
static const int MAXQ = 100000;      // 订单数上界
static const ll INF = (ll)1 << 60;

static char IN[1 << 22];
static char OUT[64];

static int  SL[MAXQ], SR[MAXQ];      // 原始订单（已换成 l < r）
static int  TL[MAXQ], TR[MAXQ];      // 按 l 计排的中间结果
static int  OL[MAXQ], OR_[MAXQ];     // 最终顺序：r 升序、同 r 按 l 升序
static int  CNT[MAXN + 2];

static ll   C[MAXN];
static ll   d[2 * 131072];           // 线段树（size = 131072 ≥ 10^5）
static ll   lz[131072];
static int  sz, lg;

static char* pIn;
// 容量可达 2^31，不能用 int 收
static inline ll rd() {
    while (*pIn < '0') ++pIn;
    ll x = 0;
    do { x = x * 10 + (*pIn - '0'); } while (*++pIn >= '0');
    return x;
}

static inline void nodeUpd(int k) {
    ll a = d[k << 1], b = d[k << 1 | 1];
    d[k] = (a < b ? a : b) + lz[k];
}
static inline void allApply(int k, ll f) {
    d[k] += f;
    if (k < sz) lz[k] += f;
}
static inline void push(int k) {
    ll f = lz[k];
    if (f) {
        d[k << 1] += f; if ((k << 1) < sz) lz[k << 1] += f;
        d[k << 1 | 1] += f; if ((k << 1 | 1) < sz) lz[k << 1 | 1] += f;
        lz[k] = 0;
    }
}

// 查询 [l, r) 的最小值；若 > 0 则把该区间整体减去这个最小值，返回减掉的值
static ll queryThenSub(int l, int r) {
    l += sz; r += sz;
    for (int i = lg; i >= 1; --i) {
        if (((l >> i) << i) != l) push(l >> i);
        if (((r >> i) << i) != r) push((r - 1) >> i);
    }
    int l0 = l, r0 = r;
    ll res = INF;
    for (int a = l, b = r; a < b; a >>= 1, b >>= 1) {
        if (a & 1) { if (d[a] < res) res = d[a]; ++a; }
        if (b & 1) { --b; if (d[b] < res) res = d[b]; }
    }
    if (res == 0) return 0;                    // 原版 d > 0 才减
    for (int a = l, b = r; a < b; a >>= 1, b >>= 1) {
        if (a & 1) allApply(a++, -res);
        if (b & 1) allApply(--b, -res);
    }
    for (int i = 1; i <= lg; ++i) {
        if (((l0 >> i) << i) != l0) nodeUpd(l0 >> i);
        if (((r0 >> i) << i) != r0) nodeUpd((r0 - 1) >> i);
    }
    return res;
}

int main() {
    size_t len = 0, r;
    while ((r = fread(IN + len, 1, sizeof(IN) - 64 - len, stdin)) > 0) len += r;
    if (len == 0) return 0;
    IN[len] = 0;
    pIn = IN;

    int n = (int)rd(), q = (int)rd();
    int m = n - 1;
    for (int i = 0; i < m; ++i) C[i] = rd();
    for (int i = 0; i < q; ++i) {
        int s = (int)rd(), t = (int)rd();
        if (s > t) { int tmp = s; s = t; t = tmp; }
        SL[i] = s; SR[i] = t;
    }

    // ---- 两趟稳定计数排序：先按 l，再按 r ----
    memset(CNT, 0, sizeof(int) * (size_t)(n + 1));
    for (int i = 0; i < q; ++i) ++CNT[SL[i]];
    { int s = 0; for (int k = 0; k < n; ++k) { int c = CNT[k]; CNT[k] = s; s += c; } }
    for (int i = 0; i < q; ++i) { int p = CNT[SL[i]]++; TL[p] = SL[i]; TR[p] = SR[i]; }

    memset(CNT, 0, sizeof(int) * (size_t)(n + 1));
    for (int i = 0; i < q; ++i) ++CNT[TR[i]];
    { int s = 0; for (int k = 0; k < n; ++k) { int c = CNT[k]; CNT[k] = s; s += c; } }
    for (int i = 0; i < q; ++i) { int p = CNT[TR[i]]++; OL[p] = TL[i]; OR_[p] = TR[i]; }

    // ---- 迭代线段树 ----
    sz = 1; lg = 0;
    while (sz < m) { sz <<= 1; ++lg; }
    memset(lz, 0, sizeof(ll) * (size_t)sz);
    for (int i = 0; i < sz; ++i) d[sz + i] = (i < m) ? C[i] : INF;
    for (int k = sz - 1; k >= 1; --k) { ll a = d[k << 1], b = d[k << 1 | 1]; d[k] = a < b ? a : b; }

    ll ans = 0;
    for (int i = 0; i < q; ++i)
        ans += queryThenSub(OL[i], OR_[i]);

    int o = snprintf(OUT, sizeof(OUT), "%lld\n", ans);
    fwrite(OUT, 1, (size_t)o, stdout);
    return 0;
}
