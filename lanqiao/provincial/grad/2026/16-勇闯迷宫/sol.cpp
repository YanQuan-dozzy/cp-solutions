// 蓝桥杯 2026 省赛 研究生组 · P · 勇闯迷宫
//
// 题意：n×m 迷宫，格子有属性 col（0..P-1）。环境属性 p 从 0 开始，每过 1 秒先移动（可停留），
//       再比较所在格属性与 p：不同则受 1 点伤害，然后 p = (p+1) mod P。整个过程最多用一次
//       技能：花 1 的代价把 p 改成任意值。求 S 到 T 的最小总代价。
// 做法：状态 (格子, p)。伤害只有 0/1，用 0-1 BFS。
//       技能等价于：在某个格子处花 1，把 p 置为任意值 —— 于是
//         第 0 层从 (S,0) 出发跑 0-1 BFS；
//         第 1 层的初值是每个格子上「第 0 层最小代价 + 1」（对所有 p 相同），再跑一遍 0-1 BFS。
//       答案是两层中 T 处的最小值。
// 复杂度：O(n m P)
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, P;
    if (scanf("%d %d %d", &n, &m, &P) != 3) return 0;
    vector<string> mp(n);
    char buf[512];
    for (int i = 0; i < n; ++i) { scanf("%s", buf); mp[i] = buf; }
    vector<int> col(n * m, 0);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j) scanf("%d", &col[i * m + j]);

    int S = -1, T = -1;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j) {
            if (mp[i][j] == 'S') S = i * m + j;
            if (mp[i][j] == 'T') T = i * m + j;
        }
    const int INF = 1000000000;
    const int STATES = n * m * P;
    vector<int> dist(STATES, INF);
    deque<int> dq;
    auto relax = [&](int s, int nd) {
        if (nd < dist[s]) {
            dist[s] = nd;
            if (nd & 1) dq.push_back(s); else dq.push_front(s);
        }
    };
    dist[S * P + 0] = 0;
    dq.push_front(S * P + 0);
    int dr[5] = {0, 0, 1, -1, 0}, dc[5] = {1, -1, 0, 0, 0};
    while (!dq.empty()) {
        int s = dq.front(); dq.pop_front();
        int cell = s / P, p = s % P, d = dist[s];
        int r = cell / m, c = cell % m;
        for (int k = 0; k < 5; ++k) {
            int nr = r + dr[k], nc = c + dc[k];
            if (nr < 0 || nr >= n || nc < 0 || nc >= m) continue;
            if (mp[nr][nc] == '#') continue;
            int ncell = nr * m + nc;
            int nd = d + (col[ncell] != p ? 1 : 0);
            relax(ncell * P + (p + 1) % P, nd);
        }
    }

    // 技能：每个格子花 1 把 p 置为任意值
    vector<int> seed(n * m, INF);
    for (int cell = 0; cell < n * m; ++cell) {
        int best = INF;
        for (int p = 0; p < P; ++p) best = min(best, dist[cell * P + p]);
        seed[cell] = (best >= INF) ? INF : best + 1;
    }
    vector<int> dist0;
    dist0.swap(dist);                       // 释放第 0 层

    vector<int> dist1(STATES, INF);
    for (int cell = 0; cell < n * m; ++cell) {
        if (seed[cell] >= INF) continue;
        for (int p = 0; p < P; ++p) {
            int s = cell * P + p;
            if (seed[cell] < dist1[s]) { dist1[s] = seed[cell]; dq.push_front(s); }
        }
    }
    while (!dq.empty()) {
        int s = dq.front(); dq.pop_front();
        int cell = s / P, p = s % P, d = dist1[s];
        int r = cell / m, c = cell % m;
        for (int k = 0; k < 5; ++k) {
            int nr = r + dr[k], nc = c + dc[k];
            if (nr < 0 || nr >= n || nc < 0 || nc >= m) continue;
            if (mp[nr][nc] == '#') continue;
            int ncell = nr * m + nc;
            int nd = d + (col[ncell] != p ? 1 : 0);
            int ns = ncell * P + (p + 1) % P;
            if (nd < dist1[ns]) {
                dist1[ns] = nd;
                if (nd & 1) dq.push_back(ns); else dq.push_front(ns);
            }
        }
    }

    int ans = INF;
    for (int p = 0; p < P; ++p) {
        ans = min(ans, dist0[T * P + p]);
        ans = min(ans, dist1[T * P + p]);
    }
    printf("%d\n", ans >= INF ? -1 : ans);
    return 0;
}
