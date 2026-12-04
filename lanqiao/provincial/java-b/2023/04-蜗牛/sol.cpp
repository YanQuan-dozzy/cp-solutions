// 蓝桥杯 2023 省赛 Java B 组 · D · 蜗牛（C++ 转写）
// dp0[i] = 到第 i 根竹竿底部的最近时间；dp1[i] = 到第 i 根本身出口高度 b_i 的最近时间
// 竹竿上爬 1/0.7 秒每单位、下爬 1/1.3 秒每单位；x 轴上 1 秒每单位；传送 0 秒
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<double> x(n + 1), a(n + 1), b(n + 1);
    for (int i = 1; i <= n; ++i) scanf("%lf", &x[i]);
    for (int i = 1; i < n; ++i) {           // 第 i 根的出口 a_i、第 i+1 根的入口 b_{i+1}
        scanf("%lf", &a[i]);
        scanf("%lf", &b[i + 1]);
    }
    const double UP = 1.0 / 0.7, DOWN = 1.0 / 1.3, INF = 1e18;
    vector<double> dp0(n + 1, INF), dp1(n + 1, INF);
    dp0[1] = x[1];
    dp1[1] = x[1] + a[1] * UP;
    for (int i = 1; i < n; ++i) {
        dp0[i + 1] = min(dp0[i + 1], dp0[i] + (x[i + 1] - x[i]));
        dp0[i + 1] = min(dp0[i + 1], dp1[i] + b[i] * DOWN + (x[i + 1] - x[i]));
        double t = min(dp0[i] + a[i] * UP,
                       dp1[i] + fabs(a[i] - b[i]) * (a[i] > b[i] ? UP : DOWN));
        dp1[i + 1] = min(dp1[i + 1], t);
    }
    double ans = min(dp0[n], dp1[n] + b[n] * DOWN);
    printf("%.2f\n", ans);
    return 0;
}
