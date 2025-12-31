// 蓝桥杯 2023 国赛 C/C++ B 组 · E · 数三角
// 编程：n 个点，统计能组成等腰三角形的三元组个数。
// 做法：枚举等腰顶点 i，按到其余点的平方距离分组；同组内任取两点与 i 等长，
//       叉乘判共线，共线（三点一线，退化）的舍去。整数坐标下不存在等边三角形，不会重复计数。
// 复杂度 O(n^2) 分组 + 组内枚举；距离/叉乘用 long long 防溢出。
#include <bits/stdc++.h>
using namespace std;

struct Point { long long x, y; };

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<Point> p(n);
    for (auto &pt : p) cin >> pt.x >> pt.y;

    long long ans = 0;

    for (int i = 0; i < n; ++i) {
        // 平方距离 -> 位于该距离上的点编号
        unordered_map<long long, vector<int>> groups;
        groups.reserve(n * 2);

        for (int j = 0; j < n; ++j) {
            if (j == i) continue;
            long long dx = p[j].x - p[i].x;
            long long dy = p[j].y - p[i].y;
            long long d2 = dx * dx + dy * dy;
            groups[d2].push_back(j);
        }

        for (auto &[d2, vec] : groups) {
            int sz = (int)vec.size();
            for (int a = 0; a < sz; ++a) {
                int ja = vec[a];
                long long ax = p[ja].x - p[i].x;
                long long ay = p[ja].y - p[i].y;
                for (int b = a + 1; b < sz; ++b) {
                    int jb = vec[b];
                    long long bx = p[jb].x - p[i].x;
                    long long by = p[jb].y - p[i].y;
                    // 叉乘为 0 => 三点共线，退化三角形，舍去
                    if (ax * by - ay * bx == 0) continue;
                    ++ans;
                }
            }
        }
    }

    cout << ans << "\n";
    return 0;
}
