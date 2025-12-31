// 蓝桥杯 2020 国赛 C/C++ C 组 · C · 扩散
// 做法：四个初始黑点同时多源 BFS，每向外扩散一层记一分钟，扩散满 2020 层后统计黑色格子数。
//       坐标整体平移 2020 避免负数下标；等价于统计与任一原点曼哈顿距离 ≤ 2020 的格子并集。
// 复杂度：网格约 6061 × 6041；答案：20312088。
#include <bits/stdc++.h>
using namespace std;

const int SH = 2020;
const int W = 6061, H = 6041, R = 2020;
char vis[W][H];

struct P { int x, y, t; };

int main() {
    vector<P> cs = {{0, 0, 0}, {2020, 11, 0}, {11, 14, 0}, {2000, 2000, 0}};
    queue<P> q;
    for (auto c : cs) {
        vis[c.x + SH][c.y + SH] = 1;
        q.push(c);
    }

    long long ans = 0;
    const int dx[4] = {-1, 1, 0, 0};
    const int dy[4] = {0, 0, -1, 1};
    while (!q.empty()) {
        P u = q.front(); q.pop();
        ++ans;
        if (u.t == R) continue;
        for (int d = 0; d < 4; ++d) {
            int nx = u.x + dx[d], ny = u.y + dy[d];
            int ax = nx + SH, ay = ny + SH;
            if (ax < 0 || ax >= W || ay < 0 || ay >= H || vis[ax][ay]) continue;
            vis[ax][ay] = 1;
            q.push({nx, ny, u.t + 1});
        }
    }
    cout << ans << "\n";
    return 0;
}
