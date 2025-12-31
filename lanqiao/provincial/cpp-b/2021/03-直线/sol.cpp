// 蓝桥杯 2021 省赛 B 组 C · 直线
//
// 题意：平面上给定 20 x 21 个整点（横坐标 0..19，纵坐标 0..20），
//   这些点最多能确定多少条不同的直线。
//
// 做法：两点确定一条直线。把直线写成一般式 Ax + By + C = 0，
//   对 (A, B, C) 同除 gcd 约分，并统一符号（第一个非零元为正），
//   这样同一条直线在 set 里只会出现一次。
//   两点 (x1,y1)、(x2,y2) 对应：
//     A = y1 - y2,  B = x2 - x1,  C = x1*y2 - x2*y1
//
//   点数 420，点对数约 8.8 万，set 去重绰绰有余。
// 答案：40257
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using Line = tuple<ll, ll, ll>;

int main() {
    vector<pair<int, int>> pts;
    for (int x = 0; x < 20; ++x)
        for (int y = 0; y <= 20; ++y)
            pts.push_back({x, y});

    set<Line> S;
    int n = (int)pts.size();
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j) {
            ll x1 = pts[i].first, y1 = pts[i].second;
            ll x2 = pts[j].first, y2 = pts[j].second;
            ll A = y1 - y2, B = x2 - x1, C = x1 * y2 - x2 * y1;
            ll g = __gcd(__gcd(abs(A), abs(B)), abs(C));
            if (g == 0) continue;                 // 两点重合，不会发生
            A /= g; B /= g; C /= g;
            if (A < 0 || (A == 0 && B < 0)) { A = -A; B = -B; C = -C; }
            S.insert({A, B, C});
        }
    printf("%d\n", (int)S.size());
    return 0;
}
