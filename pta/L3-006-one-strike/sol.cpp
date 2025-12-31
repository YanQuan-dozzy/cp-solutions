#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct Pt { ll x, y; };

ll cross(const Pt& a, const Pt& b, const Pt& c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}
bool convex(const vector<Pt>& p) {
    int n = p.size(), sign = 0;
    for (int i = 0; i < n; ++i) {
        ll cr = cross(p[i], p[(i + 1) % n], p[(i + 2) % n]);
        if (cr == 0) return false;
        int s = cr > 0 ? 1 : -1;
        if (sign == 0) sign = s;
        else if (s != sign) return false;
    }
    return true;
}
ll area2abs(const vector<Pt>& p) {
    ll s = 0; int n = p.size();
    for (int i = 0; i < n; ++i)
        s += p[i].x * p[(i + 1) % n].y - p[(i + 1) % n].x * p[i].y;
    return llabs(s);
}
Pt tr(const Pt& p, int t) {              // 8 种 D4 变换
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
bool solve(const vector<Pt>& A, const vector<Pt>& B) {
    if (!convex(A) || !convex(B)) return false;
    ll a2A = area2abs(A), a2B = area2abs(B);
    int kA = A.size(), kB = B.size();
    vector<Pt> Bt(kB);

    for (int i = 0; i < kA; ++i) {
        Pt uA = A[i], vA = A[(i + 1) % kA];
        ll ex = vA.x - uA.x, ey = vA.y - uA.y;
        for (int j = 0; j < kB; ++j) {
            for (int t = 0; t < 8; ++t) {
                Pt uB = tr(B[j], t);
                Pt vB = tr(B[(j + 1) % kB], t);
                ll dx = vB.x - uB.x, dy = vB.y - uB.y;

                for (int rev = 0; rev < 2; ++rev) {   // 同向 / 反向对齐切口
                    Pt shift;
                    if (rev == 0) {
                        if (dx != ex || dy != ey) continue;
                        shift = {uA.x - uB.x, uA.y - uB.y};
                    } else {
                        if (dx != -ex || dy != -ey) continue;
                        shift = {uA.x - vB.x, uA.y - vB.y};
                    }

                    ll xmin = LLONG_MAX, xmax = LLONG_MIN, ymin = LLONG_MAX, ymax = LLONG_MIN;
                    for (int q = 0; q < kB; ++q) {
                        Bt[q] = tr(B[q], t);
                        Bt[q].x += shift.x; Bt[q].y += shift.y;
                        xmin = min(xmin, Bt[q].x); xmax = max(xmax, Bt[q].x);
                        ymin = min(ymin, Bt[q].y); ymax = max(ymax, Bt[q].y);
                    }
                    for (auto& p : A) {
                        xmin = min(xmin, p.x); xmax = max(xmax, p.x);
                        ymin = min(ymin, p.y); ymax = max(ymax, p.y);
                    }

                    ll maxA = LLONG_MIN, minA = LLONG_MAX;
                    for (auto& p : A) {
                        ll c = ex * (p.y - uA.y) - ey * (p.x - uA.x);
                        maxA = max(maxA, c); minA = min(minA, c);
                    }
                    ll maxB = LLONG_MIN, minB = LLONG_MAX;
                    for (auto& p : Bt) {
                        ll c = ex * (p.y - uA.y) - ey * (p.x - uA.x);
                        maxB = max(maxB, c); minB = min(minB, c);
                    }
                    bool opposite = (maxA <= 0 && minB >= 0) || (minA >= 0 && maxB <= 0);
                    if (!opposite) continue;

                    ll box2 = 2 * (xmax - xmin) * (ymax - ymin);
                    if (a2A + a2B == box2) return true;
                }
            }
        }
    }
    return false;
}
int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    while (N--) {
        int ka; scanf("%d", &ka);
        vector<Pt> A(ka);
        for (int i = 0; i < ka; ++i) scanf("%lld %lld", &A[i].x, &A[i].y);
        int kb; scanf("%d", &kb);
        vector<Pt> B(kb);
        for (int i = 0; i < kb; ++i) scanf("%lld %lld", &B[i].x, &B[i].y);
        puts(solve(A, B) ? "YES" : "NO");
    }
    return 0;
}
