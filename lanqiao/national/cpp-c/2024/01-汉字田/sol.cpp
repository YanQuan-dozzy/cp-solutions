// 蓝桥杯 2024 国赛 C/C++ C 组 · A · 汉字田（结果填空）
// 题意：田字格 3×3 共 9 个点，求恰好只经过其中两个点的直线有多少条。
// 做法：枚举 C(9,2)=36 对点，用归一化直线方程 (a,b,c) 分组，统计恰含 2 个点的直线数。
// 答案：12。
#include <bits/stdc++.h>
using namespace std;

int gcd(int a, int b) { return b ? gcd(b, a % b) : a; }

int main() {
    vector<pair<int, int>> pts;
    for (int x = 0; x < 3; ++x)
        for (int y = 0; y < 3; ++y) pts.push_back({x, y});

    map<tuple<int, int, int>, set<pair<int, int>>> lines;
    for (int i = 0; i < 9; ++i) {
        for (int j = i + 1; j < 9; ++j) {
            int x1 = pts[i].first, y1 = pts[i].second;
            int x2 = pts[j].first, y2 = pts[j].second;
            int a = y2 - y1, b = x1 - x2, c = x2 * y1 - x1 * y2;
            int g = gcd(gcd(abs(a), abs(b)), abs(c));
            a /= g; b /= g; c /= g;
            if (a < 0 || (a == 0 && b < 0)) { a = -a; b = -b; c = -c; }
            lines[{a, b, c}].insert(pts[i]);
            lines[{a, b, c}].insert(pts[j]);
        }
    }

    int ans = 0;
    for (const auto &[k, s] : lines) {
        if (s.size() == 2) ++ans;
    }
    cout << ans << "\n";
    return 0;
}
