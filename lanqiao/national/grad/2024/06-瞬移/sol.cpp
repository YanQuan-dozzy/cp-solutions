// 蓝桥杯 2024 国赛 研究生组 · F · 瞬移
// 数轴秘境，每次位移为可选两数之和；位置按 (p + s - 1) mod L + 1 环形前进。
// 以位置为结点做 BFS，边权为 1，求从 1 到 L 的最少步数；不可达输出 -1。
// 先把所有两数之和对 L 取模去重，BFS 复杂度 O(L · 不同余数个数) ≤ O(L²)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, L;
    cin >> n >> L;

    vector<long long> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    set<long long> stepSet;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            stepSet.insert((a[i] + a[j]) % L);
        }
    }
    vector<long long> steps(stepSet.begin(), stepSet.end());

    vector<int> dist(L + 1, -1);
    queue<int> q;
    dist[1] = 0;
    q.push(1);

    while (!q.empty()) {
        int p = q.front();
        q.pop();
        for (long long s : steps) {
            int nxt = (int)(((p - 1 + s) % L + L) % L) + 1;
            if (dist[nxt] == -1) {
                dist[nxt] = dist[p] + 1;
                q.push(nxt);
            }
        }
    }

    cout << dist[L] << "\n";
    return 0;
}
