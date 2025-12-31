// 蓝桥杯 2025 省赛 C/C++ A 组 · G · 地雷阵
// 题意：第一象限有 n 个圆形雷区（圆心 (x_i,y_i)，半径 r_i，且 r_i < min(x_i,y_i)），
//       从原点沿 [0, pi/2] 内均匀随机的方向直线前进，求不踩雷的概率（保留 3 位小数）。
// 做法：设方向角 θ，雷 i 被命中 <=> 圆心到射线距离 <= r_i。
//       记 D = hypot(x,y)，φ = atan2(y,x)，则距离 = |D sin(θ-φ)|，
//       被命中的 θ 集合恰为区间 [φ-Δ, φ+Δ]，Δ = asin(r_i/D)（r_i < D 保证 Δ 有定义）。
//       把区间截到 [0, pi/2] 后按左端点排序做区间并，概率 = 1 - 并集长度 / (pi/2)。
// 复杂度：O(n log n)
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    const double HALF_PI = acos(-1.0) / 2.0;
    vector<pair<double, double>> seg;
    seg.reserve(n);
    for (int i = 0; i < n; ++i) {
        double x, y, r;
        scanf("%lf %lf %lf", &x, &y, &r);
        double D = hypot(x, y);            // 圆心到原点距离
        double phi = atan2(y, x);          // 圆心方位角
        double dt = asin(r / D);           // 半张角（r < D 恒成立）
        double lo = max(0.0, phi - dt);
        double hi = min(HALF_PI, phi + dt);
        if (lo < hi) seg.push_back({lo, hi});
    }
    sort(seg.begin(), seg.end());
    double covered = 0.0, curL = 0.0, curR = -1.0;
    bool has = false;
    for (auto &pr : seg) {
        if (!has) { curL = pr.first; curR = pr.second; has = true; continue; }
        if (pr.first <= curR) {
            curR = max(curR, pr.second);
        } else {
            covered += curR - curL;
            curL = pr.first; curR = pr.second;
        }
    }
    if (has) covered += curR - curL;
    double ans = 1.0 - covered / HALF_PI;
    if (ans < 0) ans = 0;
    printf("%.3f\n", ans);
    return 0;
}
