#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

typedef long long ll;

typedef struct { ll x, lo, hi; } Seg;
typedef struct { ll num, den; } Frac;

static int lessFrac(const Frac *a, const Frac *b) {
    return (__int128)a->num * b->den < (__int128)b->num * a->den;
}

int main(void) {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    Seg *segs = (Seg *)malloc(sizeof(Seg) * (size_t)(n > 0 ? n : 1));
    int allSameX = 1;
    ll commonX = 0;
    for (int i = 0; i < n; ++i) {
        ll x, y1, y2;
        scanf("%lld %lld %lld", &x, &y1, &y2);
        if (y1 < y2) { ll t = y1; y1 = y2; y2 = t; }
        segs[i].x = x; segs[i].lo = y2; segs[i].hi = y1;
        if (i == 0) commonX = x;
        else if (x != commonX) allSameX = 0;
    }

    if (allSameX) {
        ll low = LLONG_MIN, high = LLONG_MAX;
        for (int i = 0; i < n; ++i) {
            if (segs[i].lo > low) low = segs[i].lo;
            if (segs[i].hi < high) high = segs[i].hi;
        }
        printf("%lld %lld %lld %lld\n", commonX, low, commonX, low + 1);
        return 0;
    }

    for (int b = 0; b < n; ++b) {
        ll px = segs[b].x, py = segs[b].lo;

        int hasLo = 0, hasHi = 0, ok = 1;
        Frac lo = {0, 1}, hi = {0, 1};
        ll loX = 0, loY = 0, hiX = 0, hiY = 0;

        for (int q = 0; q < n; ++q) {
            ll dx = segs[q].x - px;
            if (dx == 0) {
                if (py < segs[q].lo || py > segs[q].hi) { ok = 0; break; }
                continue;
            }
            ll dyLow = segs[q].lo - py;
            ll dyHigh = segs[q].hi - py;
            Frac curLo, curHi;
            ll curLoX, curLoY, curHiX, curHiY;
            if (dx > 0) {
                curLo.num = dyLow; curLo.den = dx;
                curHi.num = dyHigh; curHi.den = dx;
                curLoX = segs[q].x; curLoY = segs[q].lo;
                curHiX = segs[q].x; curHiY = segs[q].hi;
            } else {
                ll posDx = -dx;
                curLo.num = -dyHigh; curLo.den = posDx;
                curHi.num = -dyLow; curHi.den = posDx;
                curLoX = segs[q].x; curLoY = segs[q].hi;
                curHiX = segs[q].x; curHiY = segs[q].lo;
            }
            if (!hasLo || lessFrac(&lo, &curLo)) {
                lo = curLo; loX = curLoX; loY = curLoY; hasLo = 1;
            }
            if (!hasHi || lessFrac(&curHi, &hi)) {
                hi = curHi; hiX = curHiX; hiY = curHiY; hasHi = 1;
            }
            if (hasLo && hasHi && lessFrac(&hi, &lo)) { ok = 0; break; }
        }

        if (ok) {
            if (hasLo) printf("%lld %lld %lld %lld\n", px, py, loX, loY);
            else printf("%lld %lld %lld %lld\n", px, py, hiX, hiY);
            return 0;
        }
    }
    return 0;
}
