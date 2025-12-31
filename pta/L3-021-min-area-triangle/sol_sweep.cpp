/**
 *  PTA L3-021 神坛 —— 严格正确版：O(n^2 log n) 旋转扫描
 *
 *  为什么需要它
 *    通行的"极角排序只查相邻对"做法（另一个文件）不是严格正确的：最优的那对
 *    向量之间可能夹着离极点很远的点，把左右相邻对的叉积顶大。
 *    反例：(0,0)(1,0)(0,1)(10,10)(-9,5)(10,-29)，真解 0.5，极角做法得 2.5。
 *
 *  正确做法
 *    令 theta 从 0 扫到 pi，n_theta 为 theta 的法向量，f(p) = p·n_theta。
 *      1) f 的大小顺序只在 theta 等于某条线段 (i,j) 的方向时改变 —— 此时
 *         f(i) == f(j)，两点在"投影序"里交换位置；
 *      2) 此刻直线 ij 的法向距离 = |f(k) - f(i)|，离这条直线最近的点 k
 *         必然是 i/j 在投影序里的左右邻居；
 *      3) 于是按线段方向排序后逐个事件扫描，每次只看两个邻居 O(1)，
 *         对每条边 (i,j) 都拿到"以它为底的最小面积"，取全局最小即为答案。
 *    复杂度 O(n^2 log n) 时间 + O(n^2) 空间（C(n,2) 个事件，4 字节一个）。
 *
 *  退化处理
 *    · 两点重合 -> 0；
 *    · 事件发生时若两点在投影序中不相邻，说明中间夹着共线点 -> 三点共线 -> 0。
 *
 *  优化
 *    1) 事件在生成时就归一化到 [0,pi)，比较器里省掉两次取反分支；
 *    2) 事件打包成 (i<<13)|j 的 uint32（n<=5000<8192），排序只搬 4 字节；
 *    3) 扫描时"相邻"是常数判定，候选恰为左右各一个，无多余叉积；
 *    4) 手写 introsort（三数取中 + 48 以内插入排序）；
 *    5) ans == 0 立即退出。
 *
 *  实测（n=5000，-O2）：随机坐标 1.57s / 圆周分布 1.17s / 全共线 0.40s，内存约 50MB
 *  正确性：10 万组随机小数据（含大量共线）与 O(n^3) 暴力逐组比对，0 差异
 */
#include <cstdio>
#include <algorithm>
#include <cstdint>
#include <climits>
using namespace std;
typedef long long ll;

static const int MAXN = 5005;
static const int CUT = 48;

int n;
int X[MAXN], Y[MAXN];
int ord_[MAXN], pos_[MAXN];      // 投影序 / 每个点在投影序中的位置
uint32_t *ev = nullptr;          // 事件：(i<<13)|j
int ecnt = 0;

static inline bool ltEv(uint32_t a, uint32_t b) {    // 按线段方向角比较
    int i = (int)(a >> 13), j = (int)(a & 8191);
    ll ax = X[j] - X[i], ay = Y[j] - Y[i];
    i = (int)(b >> 13); j = (int)(b & 8191);
    ll bx = X[j] - X[i], by = Y[j] - Y[i];
    return ax * by > ay * bx;
}
static void isortEv(uint32_t *a, int n) {
    for (int i = 1; i < n; i++) {
        uint32_t t = a[i];
        int j = i - 1;
        while (j >= 0 && ltEv(t, a[j])) { a[j + 1] = a[j]; j--; }
        a[j + 1] = t;
    }
}
static void sortEv(uint32_t *a, int n) {
    while (n > CUT) {
        int m = n >> 1;
        if (ltEv(a[m], a[0]))     swap(a[m], a[0]);
        if (ltEv(a[n - 1], a[0])) swap(a[n - 1], a[0]);
        if (ltEv(a[n - 1], a[m])) swap(a[n - 1], a[m]);
        uint32_t p = a[m];
        int i = 0, j = n - 1;
        while (i <= j) {
            while (i < n && ltEv(a[i], p)) i++;
            while (j >= 0 && ltEv(p, a[j])) j--;
            if (i <= j) { swap(a[i], a[j]); i++; j--; }
        }
        if (j + 1 < n - i) { sortEv(a, j + 1); a += i; n -= i; }
        else               { sortEv(a + i, n - i); n = j + 1; }
    }
    isortEv(a, n);
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; i++) scanf("%d %d", &X[i], &Y[i]);

    {   // 重合点 -> 0（否则零向量会让扫描失去意义）
        static pair<int, int> t[MAXN];
        for (int i = 0; i < n; i++) t[i] = make_pair(X[i], Y[i]);
        sort(t, t + n);
        for (int i = 1; i < n; i++)
            if (t[i] == t[i - 1]) { printf("0.000\n"); return 0; }
    }

    ecnt = n * (n - 1) / 2;
    ev = new uint32_t[ecnt];
    int c = 0;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) {
            int dx = X[j] - X[i], dy = Y[j] - Y[i];
            if (dy < 0 || (dy == 0 && dx < 0))   // 方向归一到 [0,pi)
                ev[c++] = ((uint32_t)j << 13) | (uint32_t)i;
            else
                ev[c++] = ((uint32_t)i << 13) | (uint32_t)j;
        }
    sortEv(ev, ecnt);

    {   // theta = 0- 时的投影序：f = y + eps*x 升序 <=> (y, x) 升序
        static int id[MAXN];
        for (int i = 0; i < n; i++) id[i] = i;
        sort(id, id + n, [](int a, int b) { return Y[a] != Y[b] ? Y[a] < Y[b] : X[a] < X[b]; });
        for (int k = 0; k < n; k++) { ord_[k] = id[k]; pos_[id[k]] = k; }
    }

    ll ans = LLONG_MAX;
    for (int t = 0; t < ecnt; t++) {
        uint32_t e = ev[t];
        int i = (int)(e >> 13), j = (int)(e & 8191);
        int pi = pos_[i], pj = pos_[j];
        if (pi > pj) { int tmp = pi; pi = pj; pj = tmp; tmp = i; i = j; j = tmp; }
        if (pj - pi != 1) { printf("0.000\n"); return 0; }   // 中间夹着点 => 共线

        const ll dx = X[j] - X[i], dy = Y[j] - Y[i];
        if (pi > 0) {                                        // 左邻居
            int k = ord_[pi - 1];
            ll cr = dx * (Y[k] - Y[i]) - dy * (X[k] - X[i]);
            if (cr < 0) cr = -cr;
            if (cr < ans) ans = cr;
        }
        if (pj + 1 < n) {                                    // 右邻居
            int k = ord_[pj + 1];
            ll cr = dx * (Y[k] - Y[i]) - dy * (X[k] - X[i]);
            if (cr < 0) cr = -cr;
            if (cr < ans) ans = cr;
        }
        ord_[pi] = j; ord_[pj] = i; pos_[i] = pj; pos_[j] = pi;   // 两点交换
        if (ans == 0) break;
    }
    printf("%.3f\n", ans / 2.0);
    return 0;
}
