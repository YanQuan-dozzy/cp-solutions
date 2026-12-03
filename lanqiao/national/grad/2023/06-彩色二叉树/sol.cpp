// 蓝桥杯 2023 国赛 研究生组 · F · 彩色二叉树
// 题意：堆式编号完全二叉树（父 u/2，子 2u、2u+1）。
//   操作 1 x y z：把与 x 距离 ≤ y 的结点全部染成 z；操作 2 x：查询 x 的颜色。
// 做法（离线等价的在线反向扫描）：
//   只记录每次染色操作 (x,y,z)。查询结点 u 时，按时间倒序遍历已记录的染色，
//   第一棵满足 dist(x,u) ≤ y 的染色即为 u 的最终颜色；都不满足则为初始色 0。
//   不需要真正展开染色球，避免大半径 BFS 遍历整棵树。
// 距离：堆式完全二叉树中 depth(u)=⌊log2 u⌋，两点距离 = depth(a)+depth(b)-2·depth(LCA)，
//   LCA 用同时上跳求得，单次 O(log n)。
// 复杂度：最坏 O(q²·log n)（每次查询回溯全部染色）；实际数据染色覆盖频繁，回溯很浅。
//   空间 O(n + q)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<int> px, py, pz;   // 按时间顺序记录的染色操作
    px.reserve(q); py.reserve(q); pz.reserve(q);

    auto depth = [](int u) { return 31 - __builtin_clz(u); };

    auto lca = [&](int a, int b) {
        while (depth(a) > depth(b)) a >>= 1;
        while (depth(b) > depth(a)) b >>= 1;
        while (a != b) { a >>= 1; b >>= 1; }
        return a;
    };

    auto dist = [&](int a, int b) {
        int c = lca(a, b);
        return depth(a) + depth(b) - 2 * depth(c);
    };

    while (q--) {
        int op;
        cin >> op;
        if (op == 2) {
            int u;
            cin >> u;
            int ans = 0;  // 初始颜色 0
            for (int i = (int)px.size() - 1; i >= 0; --i) {
                if (dist(px[i], u) <= py[i]) {
                    ans = pz[i];
                    break;
                }
            }
            cout << ans << "\n";
        } else {
            int x, y, z;
            cin >> x >> y >> z;
            px.push_back(x);
            py.push_back(y);
            pz.push_back(z);
        }
    }
    return 0;
}
