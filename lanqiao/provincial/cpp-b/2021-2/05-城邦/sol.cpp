// 蓝桥杯 2021 省赛 第二场 C/C++ B 组 · E · 城邦
//
// 题意：2021 个点的完全图，边权 = 两编号十进制各位（缺位补 0）上"不同数位"的数字之和，
//   求只连 2020 条边使全图连通的最小总费用 —— 即最小生成树。
// 做法：w(a,b) = 逐位比较，数字不同就把两者该位数字都加上；Kruskal 求 MST。
//   完全图 C(2021,2) = 2041210 条边，排序 O(E log E) 即可，答案在 int 范围内。
// 答案：4046
#include <bits/stdc++.h>
using namespace std;

const int N = 2021;
const int P10[4] = {1, 10, 100, 1000};

struct Edge {
    int u, v, w;
    bool operator<(const Edge &o) const { return w < o.w; }
};

int par[N + 1], dig[N + 1][4];

int find(int x) { return par[x] == x ? x : par[x] = find(par[x]); }

int weight(int a, int b) {
    int s = 0;
    for (int k = 0; k < 4; ++k)
        if (dig[a][k] != dig[b][k]) s += dig[a][k] + dig[b][k];
    return s;
}

int main() {
    for (int i = 1; i <= N; ++i) {
        par[i] = i;
        for (int k = 0; k < 4; ++k) dig[i][k] = i / P10[k] % 10;
    }
    vector<Edge> es;
    es.reserve((size_t)N * (N - 1) / 2);
    for (int i = 1; i <= N; ++i)
        for (int j = i + 1; j <= N; ++j) es.push_back({i, j, weight(i, j)});
    sort(es.begin(), es.end());

    long long ans = 0;
    int used = 0;
    for (const Edge &e : es) {
        int ru = find(e.u), rv = find(e.v);
        if (ru == rv) continue;
        par[ru] = rv;
        ans += e.w;
        if (++used == N - 1) break;
    }
    printf("%lld\n", ans);
    return 0;
}
