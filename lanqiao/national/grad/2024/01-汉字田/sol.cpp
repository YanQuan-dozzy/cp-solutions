// 蓝桥杯 2024 国赛 研究生组 · A · 汉字田（结果填空）
// 9 个点排成 3×3 田字格；枚举所有点对，规范化直线（方向 + 截距）去重，
// 统计每条直线上的点数，输出恰好经过 2 个点的直线条数。
// 答案：12。组合核对：C(9,2)=36 个点对，8 条三点线（3 行 3 列 2 对角）各占 3 个点对，
// 剩余 36 - 8×3 = 12 个点对各确定一条两点直线。
#include <bits/stdc++.h>
using namespace std;

int gcd(int a, int b) { return b ? gcd(b, a % b) : a; }

int main() {
    vector<pair<int, int>> p;
    for (int x = 0; x < 3; ++x)
        for (int y = 0; y < 3; ++y)
            p.emplace_back(x, y);

    map<tuple<int, int, long long>, set<pair<int, int>>> lines;

    for (int i = 0; i < 9; ++i) {
        for (int j = i + 1; j < 9; ++j) {
            int x1 = p[i].first, y1 = p[i].second;
            int x2 = p[j].first, y2 = p[j].second;
            int dx = x2 - x1, dy = y2 - y1;
            int g = gcd(abs(dx), abs(dy));
            dx /= g; dy /= g;
            if (dx < 0 || (dx == 0 && dy < 0)) { dx = -dx; dy = -dy; }
            long long c = 1LL * dy * x1 - 1LL * dx * y1;
            auto key = make_tuple(dx, dy, c);
            lines[key].insert(p[i]);
            lines[key].insert(p[j]);
        }
    }

    int ans = 0;
    for (const auto &[k, pts] : lines)
        if (pts.size() == 2) ++ans;

    cout << ans << "\n";  // 12
    return 0;
}
