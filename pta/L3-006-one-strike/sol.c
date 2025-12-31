#include <stdio.h>
#include <limits.h>

typedef long long ll;
typedef struct { ll x, y; } Pt;

static ll cross(const Pt *a, const Pt *b, const Pt *c) {
    return (b->x - a->x) * (c->y - a->y) - (b->y - a->y) * (c->x - a->x);
}

static int convex(const Pt *p, int n) {
    int sign = 0;
    for (int i = 0; i < n; ++i) {
        ll cr = cross(&p[i], &p[(i + 1) % n], &p[(i + 2) % n]);
        if (cr == 0) return 0;
        int s = cr > 0 ? 1 : -1;
        if (sign == 0) sign = s;
        else if (s != sign) return 0;
    }
    return 1;
}

static ll area2abs(const Pt *p, int n) {
    ll s = 0;
    for (int i = 0; i < n; ++i)
        s += p[i].x * p[(i + 1) % n].y - p[(i + 1) % n].x * p[i].y;
    return s < 0 ? -s : s;
}

static Pt tr(Pt p, int t) {              /* 8 种 D4 变换 */
    ll x = p.x, y = p.y;
    switch (t) {
        case 0: { Pt r = {x, y}; return r; }
        case 1: { Pt r = {-y, x}; return r; }
        case 2: { Pt r = {-x, -y}; return r; }
        case 3: { Pt r = {y, -x}; return r; }
        case 4: { Pt r = {-x, y}; return r; }
        case 5: { Pt r = {x, -y}; return r; }
        case 6: { Pt r = {y, x}; return r; }
        default:{ Pt r = {-y, -x}; return r; }
    }
}

static int solve(const Pt *A, int kA, const Pt *B, int kB) {
    if (!convex(A, kA) || !convex(B, kB)) return 0;
    ll a2A = area2abs(A, kA), a2B = area2abs(B, kB);
    Pt Bt[16];

    for (int i = 0; i < kA; ++i) {
        Pt uA = A[i], vA = A[(i + 1) % kA];
        ll ex = vA.x - uA.x, ey = vA.y - uA.y;
        for (int j = 0; j < kB; ++j) {
            for (int t = 0; t < 8; ++t) {
                Pt uB = tr(B[j], t);
                Pt vB = tr(B[(j + 1) % kB], t);
                ll dx = vB.x - uB.x, dy = vB.y - uB.y;

                for (int rev = 0; rev < 2; ++rev) {   /* 同向 / 反向对齐切口 */
                    Pt shift;
                    if (rev == 0) {
                        if (dx != ex || dy != ey) continue;
                        shift.x = uA.x - uB.x; shift.y = uA.y - uB.y;
                    } else {
                        if (dx != -ex || dy != -ey) continue;
                        shift.x = uA.x - vB.x; shift.y = uA.y - vB.y;
                    }

                    ll xmin = LLONG_MAX, xmax = LLONG_MIN, ymin = LLONG_MAX, ymax = LLONG_MIN;
                    for (int q = 0; q < kB; ++q) {
                        Bt[q] = tr(B[q], t);
                        Bt[q].x += shift.x; Bt[q].y += shift.y;
                        if (Bt[q].x < xmin) xmin = Bt[q].x;
                        if (Bt[q].x > xmax) xmax = Bt[q].x;
                        if (Bt[q].y < ymin) ymin = Bt[q].y;
                        if (Bt[q].y > ymax) ymax = Bt[q].y;
                    }
                    for (int q = 0; q < kA; ++q) {
                        if (A[q].x < xmin) xmin = A[q].x;
                        if (A[q].x > xmax) xmax = A[q].x;
                        if (A[q].y < ymin) ymin = A[q].y;
                        if (A[q].y > ymax) ymax = A[q].y;
                    }

                    ll maxA = LLONG_MIN, minA = LLONG_MAX;
                    for (int q = 0; q < kA; ++q) {
                        ll c = ex * (A[q].y - uA.y) - ey * (A[q].x - uA.x);
                        if (c > maxA) maxA = c;
                        if (c < minA) minA = c;
                    }
                    ll maxB = LLONG_MIN, minB = LLONG_MAX;
                    for (int q = 0; q < kB; ++q) {
                        ll c = ex * (Bt[q].y - uA.y) - ey * (Bt[q].x - uA.x);
                        if (c > maxB) maxB = c;
                        if (c < minB) minB = c;
                    }
                    int opposite = (maxA <= 0 && minB >= 0) || (minA >= 0 && maxB <= 0);
                    if (!opposite) continue;

                    ll box2 = 2 * (xmax - xmin) * (ymax - ymin);
                    if (a2A + a2B == box2) return 1;
                }
            }
        }
    }
    return 0;
}

int main(void) {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    Pt A[16], B[16];
    while (N--) {
        int ka;
        scanf("%d", &ka);
        for (int i = 0; i < ka; ++i) scanf("%lld %lld", &A[i].x, &A[i].y);
        int kb;
        scanf("%d", &kb);
        for (int i = 0; i < kb; ++i) scanf("%lld %lld", &B[i].x, &B[i].y);
        puts(solve(A, ka, B, kb) ? "YES" : "NO");
    }
    return 0;
}
