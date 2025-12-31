// 蓝桥杯 2020 省赛 C/C++ A 组 · D · 七段码
//
// 题意：七段数码管 a..g 中选若干段发光，要求发光的段在「相邻即连通」意义下连成一片，
//       求不同选法的个数（至少选一段）。
// 做法：枚举 1..127 全部非空子集，用并查集 / BFS 检查该子集在七段码邻接图上是否连通。
//       邻接关系：a-b, a-f, b-c, b-g, c-d, c-g, d-e, e-f, e-g, f-g。
// 复杂度 O(2^7 × 7)。答案：80。
#include <bits/stdc++.h>
using namespace std;

int main() {
    // 段编号 a=0, b=1, c=2, d=3, e=4, f=5, g=6
    const vector<vector<int>> adj = {
        {1, 5},        // a: b, f
        {0, 2, 6},     // b: a, c, g
        {1, 3, 6},     // c: b, d, g
        {2, 4},        // d: c, e
        {3, 5, 6},     // e: d, f, g
        {0, 4, 6},     // f: a, e, g
        {1, 2, 4, 5},  // g: b, c, e, f
    };

    int ans = 0;
    for (int mask = 1; mask < (1 << 7); ++mask) {
        // 从任意一个发光段出发 BFS，看能否访问到全部发光段
        int start = __builtin_ctz(mask);
        int seen = 1 << start;
        queue<int> q;
        q.push(start);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : adj[u])
                if ((mask >> v & 1) && !(seen >> v & 1)) {
                    seen |= 1 << v;
                    q.push(v);
                }
        }
        if (seen == mask) ++ans;
    }
    printf("%d\n", ans);
    return 0;
}
