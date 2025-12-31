/* 1011 Cut Rectangles
 * 两块拼成轴对齐矩形 <=> 存在一条公共内部边。枚举 8 种刚体变换、
 * 各自一条方向相反的等长边贴合，再判定合并多边形是否恰为面积相等的矩形。
 * 输入 k <= 10、N <= 20，暴力枚举足够。
 */
#include <stdio.h>

typedef struct { long long x, y; } P;

static long long cross3(P a, P b, P c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}
static P psub(P a, P b) { P r; r.x = a.x - b.x; r.y = a.y - b.y; return r; }
static P padd(P a, P b) { P r; r.x = a.x + b.x; r.y = a.y + b.y; return r; }
static long long dotp(P a, P b) { return a.x * b.x + a.y * b.y; }

static long long area2(const P *p, int n) {
    long long s = 0;
    for (int i = 0; i < n; ++i) {
        int j = (i + 1) % n;
        s += p[i].x * p[j].y - p[j].x * p[i].y;
    }
    return s;
}

static void makeCCW(P *p, int n) {
    if (area2(p, n) < 0) {
        for (int i = 0, j = n - 1; i < j; ++i, --j) {
            P t = p[i]; p[i] = p[j]; p[j] = t;
        }
    }
}

/* 严格凸（逆时针，无三点共线） */
static int convexCCW(const P *p, int n) {
    if (n < 3) return 0;
    for (int i = 0; i < n; ++i)
        if (cross3(p[(i + n - 1) % n], p[i], p[(i + 1) % n]) <= 0) return 0;
    return 1;
}

static P tmpbuf[32];

/* 去重、去直穿点；遇反向刺或退化返回 0，否则返回顶点数（>=3） */
static int simplify(const P *in, int n, P *out) {
    int qn = 0;
    for (int i = 0; i < n; ++i) {
        if (qn > 0 && out[qn - 1].x == in[i].x && out[qn - 1].y == in[i].y) continue;
        out[qn++] = in[i];
    }
    while (qn > 1 && out[0].x == out[qn - 1].x && out[0].y == out[qn - 1].y) --qn;

    int changed = 1;
    while (changed) {
        changed = 0;
        int m = qn;
        if (m < 3) break;
        int rn = 0;
        for (int i = 0; i < m; ++i) {
            P a = out[(i + m - 1) % m], b = out[i], c = out[(i + 1) % m];
            if (cross3(a, b, c) == 0) {
                if (dotp(psub(b, a), psub(c, b)) < 0) return 0;   /* 反向刺 */
                changed = 1;
            } else {
                tmpbuf[rn++] = b;
            }
        }
        for (int i = 0; i < rn; ++i) out[i] = tmpbuf[i];
        qn = rn;
    }
    if (qn < 3) return 0;
    return qn;
}

static P rectbuf[32];

static int isRect(const P *mg, int mgn, long long need) {
    int n = simplify(mg, mgn, rectbuf);
    if (n != 4) return 0;
    for (int i = 0; i < 4; ++i) {
        P a = rectbuf[(i + 3) % 4], b = rectbuf[i], c = rectbuf[(i + 1) % 4];
        if (cross3(a, b, c) <= 0) return 0;                 /* 严格左转 */
        P u = psub(b, a), v = psub(c, b);
        if (dotp(u, v) != 0) return 0;                      /* 直角 */
        if (u.x != 0 && u.y != 0) return 0;                 /* 边平行坐标轴 */
    }
    return area2(rectbuf, 4) == need;
}

static P applyT(int t, P v) {
    long long x = v.x, y = v.y, nx, ny;
    switch (t) {
        case 0: nx = x;  ny = y;  break;
        case 1: nx = -y; ny = x;  break;
        case 2: nx = -x; ny = -y; break;
        case 3: nx = y;  ny = -x; break;
        case 4: nx = x;  ny = -y; break;
        case 5: nx = -x; ny = y;  break;
        case 6: nx = y;  ny = x;  break;
        default: nx = -y; ny = -x; break;
    }
    v.x = nx; v.y = ny;
    return v;
}

static P p[16], q[16], qt[16], mg[32];

int main(void) {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    while (N--) {
        int kn, km;
        scanf("%d", &kn);
        for (int i = 0; i < kn; ++i) scanf("%lld %lld", &p[i].x, &p[i].y);
        scanf("%d", &km);
        for (int i = 0; i < km; ++i) scanf("%lld %lld", &q[i].x, &q[i].y);

        makeCCW(p, kn);
        makeCCW(q, km);

        int ans = 0;
        if (convexCCW(p, kn) && convexCCW(q, km)) {
            long long need = area2(p, kn) + area2(q, km);
            for (int t = 0; t < 8 && !ans; ++t) {
                for (int i = 0; i < km; ++i) qt[i] = applyT(t, q[i]);
                makeCCW(qt, km);
                for (int i = 0; i < kn && !ans; ++i) {
                    P a = p[i], b = p[(i + 1) % kn];
                    P ab = psub(b, a);
                    for (int j = 0; j < km && !ans; ++j) {
                        P c = qt[j], d = qt[(j + 1) % km];
                        P dc = psub(c, d);          /* q 的边反向贴合 p 的边 */
                        if (dc.x != ab.x || dc.y != ab.y) continue;
                        P off = psub(a, d);
                        int mn = 0;
                        for (int x = 1; x <= kn; ++x) mg[mn++] = p[(i + x) % kn];
                        for (int x = 2; x <= km - 1; ++x) mg[mn++] = padd(qt[(j + x) % km], off);
                        if (isRect(mg, mn, need)) ans = 1;
                    }
                }
            }
        }
        printf("%s\n", ans ? "YES" : "NO");
    }
    return 0;
}
