#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Seg {
    ll x, lo, hi;
};

struct Frac {
    ll num, den; // den > 0
};

bool lessFrac(const Frac& a, const Frac& b) {
    return (__int128)a.num * b.den < (__int128)b.num * a.den;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<Seg> segs(n);
    bool allSameX = true;
    ll commonX = 0;

    for (int i = 0; i < n; ++i) {
        ll x, y1, y2;
        cin >> x >> y1 >> y2;
        if (y1 < y2) swap(y1, y2);
        segs[i] = {x, y2, y1};

        if (i == 0) commonX = x;
        else if (x != commonX) allSameX = false;
    }

    if (allSameX) {
        ll low = LLONG_MIN, high = LLONG_MAX;
        for (auto& s : segs) {
            low = max(low, s.lo);
            high = min(high, s.hi);
        }
        cout << commonX << ' ' << low << ' '
             << commonX << ' ' << low + 1 << '\n';
        return 0;
    }

    for (const auto& base : segs) {
        ll px = base.x, py = base.lo;

        bool hasLo = false, hasHi = false;
        Frac lo{}, hi{};
        ll loX = 0, loY = 0, hiX = 0, hiY = 0;
        bool ok = true;

        for (const auto& s : segs) {
            ll dx = s.x - px;

            if (dx == 0) {
                if (py < s.lo || py > s.hi) {
                    ok = false;
                    break;
                }
                continue;
            }

            ll dyLow = s.lo - py;
            ll dyHigh = s.hi - py;

            Frac curLo, curHi;
            ll curLoX, curLoY, curHiX, curHiY;

            if (dx > 0) {
                curLo = {dyLow, dx};
                curHi = {dyHigh, dx};
                curLoX = s.x; curLoY = s.lo;
                curHiX = s.x; curHiY = s.hi;
            } else {
                ll posDx = -dx;
                curLo = {-dyHigh, posDx};
                curHi = {-dyLow, posDx};
                curLoX = s.x; curLoY = s.hi;
                curHiX = s.x; curHiY = s.lo;
            }

            if (!hasLo || lessFrac(lo, curLo)) {
                lo = curLo;
                loX = curLoX;
                loY = curLoY;
                hasLo = true;
            }

            if (!hasHi || lessFrac(curHi, hi)) {
                hi = curHi;
                hiX = curHiX;
                hiY = curHiY;
                hasHi = true;
            }

            if (hasLo && hasHi && lessFrac(hi, lo)) {
                ok = false;
                break;
            }
        }

        if (ok) {
            if (hasLo) {
                cout << px << ' ' << py << ' ' << loX << ' ' << loY << '\n';
            } else {
                cout << px << ' ' << py << ' ' << hiX << ' ' << hiY << '\n';
            }
            return 0;
        }
    }

    return 0;
}
