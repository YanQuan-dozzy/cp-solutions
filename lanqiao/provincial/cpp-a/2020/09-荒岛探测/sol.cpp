// 蓝桥杯 2020 省赛 C/C++ A 组 · I · 荒岛探测
//
// 题意：定位设备正常区域是 {P : |PA| + |PB| <= L}，即以 A、B 为焦点、长轴 L 的椭圆内部；
//       求该区域与三角形荒岛的交集面积。
// 做法：椭圆是凸的，用 2e5 个点把椭圆离散成内接凸多边形，再用三角形三条边做
//       Sutherland-Hodgman 半平面裁剪，最后鞋带公式求面积。
// 复杂度 O(n)（n = 2e5），内接多边形面积误差远小于 1e-4。
#include <bits/stdc++.h>
using namespace std;

struct Pt {
    double x, y;
};

// (a - o) × (b - o)
double cross(const Pt &o, const Pt &a, const Pt &b) {
    return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x);
}

int main() {
    double xa, ya, xb, yb, L;
    if (scanf("%lf %lf %lf %lf %lf", &xa, &ya, &xb, &yb, &L) != 5) return 0;
    Pt tri[3];
    for (int i = 0; i < 3; ++i)
        if (scanf("%lf %lf", &tri[i].x, &tri[i].y) != 2) return 0;

    double s2 = 0;
    for (int i = 0; i < 3; ++i) {
        int j = (i + 1) % 3;
        s2 += tri[i].x * tri[j].y - tri[j].x * tri[i].y;
    }
    if (fabs(s2) < 1e-12) {  // 退化三角形
        puts("0.00");
        return 0;
    }
    if (s2 < 0) swap(tri[1], tri[2]);  // 统一成逆时针，便于做半平面裁剪

    Pt A{xa, ya}, B{xb, yb};
    double c = hypot(B.x - A.x, B.y - A.y) / 2, a = L / 2;
    if (L <= 0 || a <= c) {  // 空集（含 L 小于焦距的退化情况）
        puts("0.00");
        return 0;
    }
    double b = sqrt(a * a - c * c);
    Pt M{(A.x + B.x) / 2, (A.y + B.y) / 2};
    double ux = 1, uy = 0;
    if (c > 1e-12) {
        ux = (B.x - A.x) / (2 * c);
        uy = (B.y - A.y) / (2 * c);
    }
    double vx = -uy, vy = ux;  // (u, v) 构成右手系，椭圆参数化为逆时针

    const int n = 200000;
    const double PI = acos(-1.0);
    vector<Pt> cur(n);
    for (int i = 0; i < n; ++i) {
        double th = 2 * PI * i / n, co = cos(th), si = sin(th);
        cur[i] = {M.x + a * co * ux + b * si * vx, M.y + a * co * uy + b * si * vy};
    }

    for (int e = 0; e < 3 && !cur.empty(); ++e) {
        Pt P = tri[e], Q = tri[(e + 1) % 3];
        vector<Pt> nxt;
        nxt.reserve(cur.size() + 2);
        int m = (int)cur.size();
        for (int i = 0; i < m; ++i) {
            Pt C0 = cur[i], C1 = cur[(i + 1) % m];
            double d0 = cross(P, Q, C0), d1 = cross(P, Q, C1);
            if (d0 >= 0) nxt.push_back(C0);
            if ((d0 >= 0) != (d1 >= 0)) {
                double t = d0 / (d0 - d1);
                nxt.push_back({C0.x + t * (C1.x - C0.x), C0.y + t * (C1.y - C0.y)});
            }
        }
        cur.swap(nxt);
    }

    double area = 0;
    for (int i = 0; i < (int)cur.size(); ++i) {
        int j = (i + 1) % (int)cur.size();
        area += cur[i].x * cur[j].y - cur[j].x * cur[i].y;
    }
    printf("%.2f\n", fabs(area) / 2);
    return 0;
}
