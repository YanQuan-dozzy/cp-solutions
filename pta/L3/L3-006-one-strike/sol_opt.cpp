// 迎风一刀斩 —— 计算几何枚举（深度优化版）
//
// 与 sol.cpp 逐字节一致（同样的 D4 变换、同样的贴合条件与面积判据），优化点：
//   1) scanf 换 fread 全量读入 + 手写整数解析（原版 20 对 ≒ 840 个数，scanf 占 85% 时间）；
//   2) 8 种 D4 变换后的 B 顶点只算一次（原版在 (i,j,t,rev) 四重循环里反复调 tr()，
//      出现 2·kA·kB 次；现在预处理成 TB[8][10]，并把变换后的边长、包围盒一并算好）；
//   3) 包围盒取「A 的盒 ∪ 平移后 B 的盒」，是两次 min/max 而不是再扫一遍所有顶点；
//   4) 两条边的方向投影 max/min 拆成「与 shift 无关的部分 + 常数 ex*sy-ey*sx」：
//      A 侧只依赖切口边 i、B 侧只依赖 (i,t)，各预处理一次，判定里只剩一次加法。
//
// 复杂度仍是 O(8·kA·kB) 量级的枚举，但去掉每个枚举项内部的 O(k) 扫描：
// 每个 (i,j,t,rev) 从 4k+2 次乘法降到 1 次比较 + 常数次加法。
#include <cstdio>

typedef long long ll;
struct Pt { ll x, y; };

static char IN[1 << 16];
static char OUT[1 << 12];

// ---------------- 输入 ----------------
static char* pIn;
static inline ll rd() {
    while (*pIn < '0') ++pIn;
    ll x = 0;
    do { x = x * 10 + (*pIn - '0'); } while (*++pIn >= '0');
    return x;
}

static const int MAXK = 10;

static Pt A[MAXK], B[MAXK];
static Pt TB[8][MAXK];          // TB[t][q] = 第 t 种 D4 变换后的 B[q]
static Pt EA[MAXK];             // A 的边向量
static Pt EB[8][MAXK];          // 变换 t 后 B 的边向量
static ll BX0[8], BX1[8], BY0[8], BY1[8];

static inline Pt tr(const Pt& p, int t) {
    ll x = p.x, y = p.y;
    switch (t) {
        case 0: return {x, y};
        case 1: return {-y, x};
        case 2: return {-x, -y};
        case 3: return {y, -x};
        case 4: return {-x, y};
        case 5: return {x, -y};
        case 6: return {y, x};
        default: return {-y, -x};
    }
}

static inline ll cross3(const Pt& a, const Pt& b, const Pt& c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

static bool convexN(const Pt* p, int n) {
    int sign = 0;
    for (int i = 0; i < n; ++i) {
        ll cr = cross3(p[i], p[(i + 1) % n], p[(i + 2) % n]);
        if (cr == 0) return false;
        int s = cr > 0 ? 1 : -1;
        if (sign == 0) sign = s;
        else if (s != sign) return false;
    }
    return true;
}

static ll area2absN(const Pt* p, int n) {
    ll s = 0;
    for (int i = 0; i < n; ++i)
        s += p[i].x * p[(i + 1) % n].y - p[(i + 1) % n].x * p[i].y;
    return s < 0 ? -s : s;
}

static bool solve(int kA, int kB) {
    if (!convexN(A, kA) || !convexN(B, kB)) return false;
    ll a2A = area2absN(A, kA), a2B = area2absN(B, kB);

    // ---- A 侧预处理：包围盒、边向量 ----
    ll ax0 = A[0].x, ax1 = A[0].x, ay0 = A[0].y, ay1 = A[0].y;
    for (int i = 0; i < kA; ++i) {
        Pt u = A[i], v = A[(i + 1) % kA];
        EA[i].x = v.x - u.x; EA[i].y = v.y - u.y;
        if (A[i].x < ax0) ax0 = A[i].x;
        if (A[i].x > ax1) ax1 = A[i].x;
        if (A[i].y < ay0) ay0 = A[i].y;
        if (A[i].y > ay1) ay1 = A[i].y;
    }

    // ---- B 侧预处理：8 种变换后的顶点、边向量、包围盒 ----
    for (int t = 0; t < 8; ++t) {
        ll x0 = 0, x1 = 0, y0 = 0, y1 = 0;
        for (int q = 0; q < kB; ++q) {
            TB[t][q] = tr(B[q], t);
            if (q == 0) { x0 = x1 = TB[t][q].x; y0 = y1 = TB[t][q].y; }
            else {
                if (TB[t][q].x < x0) x0 = TB[t][q].x;
                if (TB[t][q].x > x1) x1 = TB[t][q].x;
                if (TB[t][q].y < y0) y0 = TB[t][q].y;
                if (TB[t][q].y > y1) y1 = TB[t][q].y;
            }
        }
        BX0[t] = x0; BX1[t] = x1; BY0[t] = y0; BY1[t] = y1;
        for (int j = 0; j < kB; ++j) {
            EB[t][j].x = TB[t][(j + 1) % kB].x - TB[t][j].x;
            EB[t][j].y = TB[t][(j + 1) % kB].y - TB[t][j].y;
        }
    }

    for (int i = 0; i < kA; ++i) {
        const Pt uA = A[i];
        const ll ex = EA[i].x, ey = EA[i].y;

        // A 顶点在切口边法向上的投影极值（只依赖 i）
        ll maxA = ex * (A[0].y - uA.y) - ey * (A[0].x - uA.x);
        ll minA = maxA;
        for (int q = 1; q < kA; ++q) {
            ll c = ex * (A[q].y - uA.y) - ey * (A[q].x - uA.x);
            if (c > maxA) maxA = c;
            if (c < minA) minA = c;
        }

        for (int t = 0; t < 8; ++t) {
            const Pt* tb = TB[t];
            // TB[t] 顶点在 (ex,ey) 法向上的投影极值（只依赖 i,t），平移只加常数
            ll maxB = ex * (tb[0].y - uA.y) - ey * (tb[0].x - uA.x);
            ll minB = maxB;
            for (int q = 1; q < kB; ++q) {
                ll c = ex * (tb[q].y - uA.y) - ey * (tb[q].x - uA.x);
                if (c > maxB) maxB = c;
                if (c < minB) minB = c;
            }
            const Pt* eb = EB[t];
            for (int j = 0; j < kB; ++j) {
                ll dx = eb[j].x, dy = eb[j].y;
                for (int rev = 0; rev < 2; ++rev) {   // 同向 / 反向对齐切口
                    Pt shift;
                    if (rev == 0) {
                        if (dx != ex || dy != ey) continue;
                        shift.x = uA.x - tb[j].x;
                        shift.y = uA.y - tb[j].y;
                    } else {
                        if (dx != -ex || dy != -ey) continue;
                        shift.x = uA.x - tb[(j + 1) % kB].x;
                        shift.y = uA.y - tb[(j + 1) % kB].y;
                    }
                    ll d = ex * shift.y - ey * shift.x;   // 平移对投影的常数偏移
                    if (!((maxA <= 0 && minB + d >= 0) || (minA >= 0 && maxB + d <= 0)))
                        continue;
                    ll x0 = BX0[t] + shift.x, x1 = BX1[t] + shift.x;
                    ll y0 = BY0[t] + shift.y, y1 = BY1[t] + shift.y;
                    if (ax0 < x0) x0 = ax0;
                    if (ax1 > x1) x1 = ax1;
                    if (ay0 < y0) y0 = ay0;
                    if (ay1 > y1) y1 = ay1;
                    ll box2 = 2 * (x1 - x0) * (y1 - y0);
                    if (a2A + a2B == box2) return true;
                }
            }
        }
    }
    return false;
}

int main() {
    size_t len = 0, r;
    while ((r = fread(IN + len, 1, sizeof(IN) - 64 - len, stdin)) > 0) len += r;
    if (len == 0) return 0;
    IN[len] = 0;
    pIn = IN;

    int N = (int)rd();
    char* o = OUT;
    while (N--) {
        int ka = (int)rd();
        for (int i = 0; i < ka; ++i) { A[i].x = rd(); A[i].y = rd(); }
        int kb = (int)rd();
        for (int i = 0; i < kb; ++i) { B[i].x = rd(); B[i].y = rd(); }
        if (solve(ka, kb)) { *o++ = 'Y'; *o++ = 'E'; *o++ = 'S'; }
        else { *o++ = 'N'; *o++ = 'O'; }
        *o++ = '\n';
    }
    fwrite(OUT, 1, (size_t)(o - OUT), stdout);
    return 0;
}
