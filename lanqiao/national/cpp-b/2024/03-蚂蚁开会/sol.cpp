// 蓝桥杯 2024 国赛 C/C++ B 组 · C · 蚂蚁开会
// 题意：n 条线段，统计至少同时落在两条线段上的整点（不同交点去重）个数。
// 做法：对每条线段用 gcd 求出其上的全部整点并逐个计数；
//       一个整点被 ≥2 条线段经过即计入答案。共线重叠线段的重叠整点也会被自然统计。
// 复杂度：每条线段整点个数 ≤ gcd(|dx|,|dy|)+1，n≤500，坐标 ≤10000。
#include <bits/stdc++.h>
using namespace std;

struct Seg {
    int ux, uy, vx, vy;
};

int gcd(int a, int b) { return b == 0 ? a : gcd(b, a % b); }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<Seg> seg(n);
    for (int i = 0; i < n; ++i) {
        cin >> seg[i].ux >> seg[i].uy >> seg[i].vx >> seg[i].vy;
    }

    unordered_map<long long, int> cnt;
    cnt.reserve(1 << 20);

    auto key = [](int x, int y) -> long long {
        return 1LL * (x + 10000) * 20001 + (y + 10000);
    };

    for (const auto &s : seg) {
        int dx = s.vx - s.ux;
        int dy = s.vy - s.uy;
        int g = gcd(abs(dx), abs(dy));
        int sx = dx / g;
        int sy = dy / g;
        int x = s.ux, y = s.uy;
        while (!(x == s.vx && y == s.vy)) {
            ++cnt[key(x, y)];
            x += sx;
            y += sy;
        }
        ++cnt[key(s.vx, s.vy)];
    }

    int ans = 0;
    for (const auto &[k, v] : cnt) {
        if (v >= 2) ++ans;
    }
    cout << ans << "\n";
    return 0;
}
