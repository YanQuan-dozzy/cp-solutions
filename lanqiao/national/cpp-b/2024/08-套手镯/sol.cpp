// 蓝桥杯 2024 国赛 C/C++ B 组 · H · 套手镯
// 题意：N 个圆手镯，用一个 w×h 的轴对齐矩形方框（可旋转 90°）覆盖，求方框内手镯最大数量。
//       圆整体在矩形内：圆心满足 x-r ≥ 左边界、x+r ≤ 右边界，y 方向同理。
// 做法：枚举矩形左边界 L（取某圆的 x-r），筛选 x 方向满足条件的圆；
//       y 方向按 y-r 排序，用树状数组维护已入队圆的 y+r，对每个下边界 B 统计
//       y+r ≤ B+H 的圆数；最后把 w,h 交换再做一遍（旋转）。
// 复杂度：O(N^2 log N)；N≤1000，min(w,h)≤200。
#include <bits/stdc++.h>
using namespace std;

struct Circle {
    long long x, y, r;
};

int N;
long long W, H;
vector<Circle> cs;
vector<long long> xPool;

int solve(long long w, long long h) {
    int res = 0;
    for (long long L : xPool) {
        long long R = L + w;
        vector<pair<long long, long long>> line;  // (y-r, y+r)
        vector<long long> yPool;
        for (const auto &c : cs) {
            if (c.x - c.r >= L && c.x + c.r <= R) {
                line.push_back({c.y - c.r, c.y + c.r});
                yPool.push_back(c.y + c.r);
            }
        }
        sort(line.begin(), line.end());
        sort(yPool.begin(), yPool.end());
        yPool.erase(unique(yPool.begin(), yPool.end()), yPool.end());

        int sz = (int)yPool.size();
        vector<int> bit(sz + 1, 0);
        auto upd = [&](int p, int v) {
            for (; p <= sz; p += p & -p) bit[p] += v;
        };
        auto qry = [&](int p) {
            int s = 0;
            for (; p > 0; p -= p & -p) s += bit[p];
            return s;
        };

        for (const auto &l : line) {
            int idx = lower_bound(yPool.begin(), yPool.end(), l.second) - yPool.begin() + 1;
            upd(idx, 1);
        }
        for (const auto &l : line) {
            int p = upper_bound(yPool.begin(), yPool.end(), l.first + h) - yPool.begin();
            res = max(res, qry(p));
            int idx = lower_bound(yPool.begin(), yPool.end(), l.second) - yPool.begin() + 1;
            upd(idx, -1);
        }
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> N >> W >> H;
    cs.resize(N);
    for (auto &c : cs) {
        cin >> c.x >> c.y >> c.r;
        xPool.push_back(c.x - c.r);
    }
    sort(xPool.begin(), xPool.end());
    xPool.erase(unique(xPool.begin(), xPool.end()), xPool.end());

    int ans = max(solve(W, H), solve(H, W));
    cout << ans << "\n";
    return 0;
}
