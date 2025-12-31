// 蓝桥杯 2024 省赛 研究生组 · G · 最大异或结点
//
// 题意：树（0..N-1），结点有权 X_i。选两个不相邻的结点 a、b，最大化 X_a ^ X_b。
// 做法：把所有 X 插进 01 字典树（带计数）。对每个 u，把「u 自己 + u 的所有邻居」临时从树中
//       删除，查询与 X_u 异或最大的值，再把它们加回去。删改总次数 O(N)。
// 复杂度：O(N log A)
#include <bits/stdc++.h>
using namespace std;

const int BITS = 31;   // X_i <= 2^31-1

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<unsigned int> x(n);
    for (int i = 0; i < n; ++i) scanf("%u", &x[i]);
    vector<int> fa(n);
    vector<vector<int>> g(n);
    for (int i = 0; i < n; ++i) {
        scanf("%d", &fa[i]);
        if (fa[i] >= 0) { g[i].push_back(fa[i]); g[fa[i]].push_back(i); }
    }

    // 01 字典树：ch[结点][位]，cnt[结点] = 经过该结点的数个数
    int cap = (n + 2) * (BITS + 1) + 5;
    vector<array<int, 2>> ch(cap, {-1, -1});
    vector<int> cnt(cap, 0);
    int sz = 1;
    auto add = [&](unsigned int v, int d) {
        int node = 0;
        cnt[node] += d;
        for (int b = BITS - 1; b >= 0; --b) {
            int bit = (v >> b) & 1;
            if (ch[node][bit] < 0) {
                if (d < 0) return;                 // 理论上不会发生
                ch[node][bit] = sz;
                ch[sz] = {-1, -1};
                cnt[sz] = 0;
                ++sz;
            }
            node = ch[node][bit];
            cnt[node] += d;
        }
    };
    auto query = [&](unsigned int v) -> unsigned int {
        int node = 0;
        unsigned int res = 0;
        for (int b = BITS - 1; b >= 0; --b) {
            int bit = (v >> b) & 1, want = bit ^ 1;
            if (ch[node][want] >= 0 && cnt[ch[node][want]] > 0) {
                res |= 1u << b;
                node = ch[node][want];
            } else if (ch[node][bit] >= 0 && cnt[ch[node][bit]] > 0) {
                node = ch[node][bit];
            } else {
                break;
            }
        }
        return res;
    };

    for (int i = 0; i < n; ++i) add(x[i], +1);

    unsigned int ans = 0;
    for (int u = 0; u < n; ++u) {
        add(x[u], -1);
        for (int v : g[u]) add(x[v], -1);
        ans = max(ans, query(x[u]));
        add(x[u], +1);
        for (int v : g[u]) add(x[v], +1);
    }
    printf("%u\n", ans);
    return 0;
}
