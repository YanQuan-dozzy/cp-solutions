// 蓝桥杯 2023 国赛 研究生组 · F · 彩色二叉树
// 题意：堆式编号完全二叉树，操作 1 将距 x 不超过 y 的结点染成 z；操作 2 查询 x 颜色。
// 做法：父子关系为 parent=x/2，children=2x、2x+1。染色时从 x 出发 BFS 到距离 y，
//       沿途记录颜色；查询直接输出。
// 说明：本实现为 BFS 暴力版本，可通过样例；大规模数据需按树路径/颜色覆盖优化。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int> color(n + 1, 1);

    while (q--) {
        int op;
        cin >> op;
        if (op == 2) {
            int x; cin >> x;
            cout << color[x] << "\n";
        } else {
            int x, y, z;
            cin >> x >> y >> z;
            queue<pair<int, int>> que;
            vector<bool> vis(n + 1, false);
            que.push({x, 0});
            vis[x] = true;
            while (!que.empty()) {
                auto [u, d] = que.front(); que.pop();
                color[u] = z;
                if (d == y) continue;
                int pa = u / 2;
                if (pa >= 1 && !vis[pa]) { vis[pa] = true; que.push({pa, d + 1}); }
                int lc = 2 * u, rc = 2 * u + 1;
                if (lc <= n && !vis[lc]) { vis[lc] = true; que.push({lc, d + 1}); }
                if (rc <= n && !vis[rc]) { vis[rc] = true; que.push({rc, d + 1}); }
            }
        }
    }
    return 0;
}
