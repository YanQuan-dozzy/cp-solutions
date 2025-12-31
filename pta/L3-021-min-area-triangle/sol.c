#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define MAXN 5005
#define CUT 48

static int n;
static int X[MAXN], Y[MAXN];

typedef struct { int x, y; } Vec;
static Vec vu[MAXN], vl[MAXN];

static int lt(const Vec *a, const Vec *b) {          /* 同一半平面内比极角 */
    return (long long)a->x * b->y > (long long)a->y * b->x;
}

static long long absCross(const Vec *a, const Vec *b) {
    long long c = (long long)a->x * b->y - (long long)a->y * b->x;
    return c < 0 ? -c : c;
}

static void swapv(Vec *a, Vec *b) { Vec t = *a; *a = *b; *b = t; }

static void isort(Vec *a, int n) {
    for (int i = 1; i < n; i++) {
        Vec t = a[i];
        int j = i - 1;
        while (j >= 0 && lt(&t, &a[j])) { a[j + 1] = a[j]; j--; }
        a[j + 1] = t;
    }
}

static void sortVec(Vec *a, int n) {                 /* 手写 introsort，与 sol_polar.cpp 同序 */
    while (n > CUT) {
        int m = n >> 1;
        if (lt(&a[m], &a[0])) swapv(&a[m], &a[0]);
        if (lt(&a[n - 1], &a[0])) swapv(&a[n - 1], &a[0]);
        if (lt(&a[n - 1], &a[m])) swapv(&a[n - 1], &a[m]);
        Vec p = a[m];
        int i = 0, j = n - 1;
        while (i <= j) {
            while (i < n && lt(&a[i], &p)) i++;
            while (j >= 0 && lt(&p, &a[j])) j--;
            if (i <= j) { swapv(&a[i], &a[j]); i++; j--; }
        }
        if (j + 1 < n - i) { sortVec(a, j + 1); a += i; n -= i; }
        else               { sortVec(a + i, n - i); n = j + 1; }
    }
    isort(a, n);
}

typedef struct { int x, y; } Pair;
static Pair pt[MAXN];

static int cmppair(const void *pa, const void *pb) {
    const Pair *a = (const Pair *)pa, *b = (const Pair *)pb;
    if (a->x != b->x) return (a->x > b->x) - (a->x < b->x);
    return (a->y > b->y) - (a->y < b->y);
}

int main(void) {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; i++) scanf("%d %d", &X[i], &Y[i]);

    for (int i = 0; i < n; i++) { pt[i].x = X[i]; pt[i].y = Y[i]; }
    qsort(pt, (size_t)n, sizeof(Pair), cmppair);
    for (int i = 1; i < n; i++)
        if (pt[i].x == pt[i - 1].x && pt[i].y == pt[i - 1].y) {
            printf("0.000\n");
            return 0;
        }

    long long ans = LLONG_MAX;
    for (int i = 0; i < n; i++) {
        int hu = 0, hl = 0;
        const int xi = X[i], yi = Y[i];
        for (int j = 0; j < n; j++) {
            if (j == i) continue;
            int dx = X[j] - xi, dy = Y[j] - yi;
            if (dy > 0 || (dy == 0 && dx > 0)) { vu[hu].x = dx; vu[hu].y = dy; hu++; }
            else                               { vl[hl].x = dx; vl[hl].y = dy; hl++; }
        }
        sortVec(vu, hu);
        sortVec(vl, hl);

        for (int k = 1; k < hu; k++) { long long c = absCross(&vu[k - 1], &vu[k]); if (c < ans) ans = c; }
        for (int k = 1; k < hl; k++) { long long c = absCross(&vl[k - 1], &vl[k]); if (c < ans) ans = c; }
        if (hu && hl) {
            long long c = absCross(&vu[hu - 1], &vl[0]);
            if (c < ans) ans = c;
        }
        if (ans == 0) break;
    }
    printf("%.3f\n", ans / 2.0);
    return 0;
}
