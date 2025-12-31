// 蓝桥杯 2026 国赛 C/C++ A 组 · F · 独立三角形
// 题意：点只在 y=1 与 y=-1 两条水平线上；选互不共线、互不共享顶点的三角形，先最大化个数，再最大化面积和。
// 做法：三点不共线 ⟺ 两点在一条线、一点在另一条线。设上方 T 个、下方 B 个。
// 一个 (上2下1) 三角形记为 a 类，一个 (上1下2) 记为 b 类，a+b=k。
// 约束 2a+b≤T，a+2b≤B；最大 k=min(N/3, T, B)。
// 同一侧选 p 对点时，为使底边总长最大，从两端向内配对：第 r 对取最小第 r+1 个与最大第 r+1 个。
// 面积 = 底边长（两线距离为 2，面积=1/2·底·2=底）。
// 复杂度：O(N log N) 排序 + O(N) 枚举分配。
#include <bits/stdc++.h>
using namespace std;

// 预计算 sorted 数组选 p 对端点配对时的最大边长之和，F[p]。
vector<long long> pairAreas(vector<long long> a) {
    int m = (int)a.size();
    vector<long long> F(m / 2 + 1, 0);
    for (int p = 1; p <= m / 2; ++p) {
        F[p] = F[p - 1] + (a[m - p] - a[p - 1]);
    }
    return F;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<long long> top, bot;
    for (int i = 0; i < N; ++i) {
        long long x, y;
        cin >> x >> y;
        if (y == 1) top.push_back(x);
        else bot.push_back(x);
    }
    sort(top.begin(), top.end());
    sort(bot.begin(), bot.end());

    int T = (int)top.size(), B = (int)bot.size();
    int k = min({N / 3, T, B});

    auto Ft = pairAreas(top);
    auto Fb = pairAreas(bot);

    // a 个 (上2下1)，b=k-a 个 (上1下2)。
    int loA = max(0, 2 * k - B);
    int hiA = min(k, T - k);
    long long best = 0;
    for (int a = loA; a <= hiA; ++a) {
        int b = k - a;
        best = max(best, Ft[a] + Fb[b]);
    }

    cout << k << ' ' << best << '\n';
    return 0;
}
