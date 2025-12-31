#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;

// 最大独立集 = 补图的「最大团」，用「贪心着色上界」的分支限界（Tomita）求解。
// 目标顺序：先最大化水果个数，个数相同时最小化总价。
int m;
vector<int> price;
vector<array<ull, 2>> comp;      // comp[v] = 与 v 可同时选的点集（不含 v 自己）

int bestSize = -1, bestPrice = INT_MAX;
vector<int> curBest, cur;

int colBound[128], colOrder[128];

// 贪心着色：返回候选数，并给出每个候选的团大小上界（颜色编号）
int colorSort(ull* P) {
    ull rem[2] = {P[0], P[1]};
    int cnt = 0, color = 0;
    while (rem[0] || rem[1]) {
        ++color;
        ull avail[2] = {rem[0], rem[1]};
        while (avail[0] || avail[1]) {
            int v = -1;
            if (avail[0]) v = __builtin_ctzll(avail[0]);
            else v = 64 + __builtin_ctzll(avail[1]);
            avail[v >> 6] &= ~(1ULL << (v & 63));
            rem[v >> 6] &= ~(1ULL << (v & 63));
            avail[0] &= ~comp[v][0];       // 同色类里两两必须冲突 -> 去掉补图邻居
            avail[1] &= ~comp[v][1];
            colOrder[cnt] = v;
            colBound[cnt] = color;
            ++cnt;
        }
    }
    return cnt;
}

void expand(ull* P, int size, int psum) {
    int cand = __builtin_popcountll(P[0]) + __builtin_popcountll(P[1]);
    if (size + cand < bestSize) return;
    if (size + cand == bestSize && psum >= bestPrice) return;

    int n = colorSort(P);
    for (int i = n - 1; i >= 0; --i) {
        if (size + colBound[i] < bestSize) return;
        if (size + colBound[i] == bestSize && psum >= bestPrice) return;

        int v = colOrder[i];
        if (size + 1 > bestSize || (size + 1 == bestSize && psum + price[v] < bestPrice)) {
            bestSize = size + 1;
            bestPrice = psum + price[v];
            cur.push_back(v);
            curBest = cur;
            cur.pop_back();
        }
        ull Q[2] = {P[0] & comp[v][0], P[1] & comp[v][1]};
        cur.push_back(v);
        expand(Q, size + 1, psum + price[v]);
        cur.pop_back();
        P[v >> 6] &= ~(1ULL << (v & 63));
    }
}

int main() {
    int nTips;
    if (scanf("%d %d", &nTips, &m) != 2) return 0;
    vector<pair<int, int>> tips(nTips);
    for (auto& t : tips) scanf("%d %d", &t.first, &t.second);

    vector<int> ids(m);
    price.assign(m, 0);
    for (int i = 0; i < m; ++i) scanf("%d %d", &ids[i], &price[i]);

    // 按 ID 升序重编号，输出时自然有序
    vector<int> ord(m);
    iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [&](int a, int b) { return ids[a] < ids[b]; });
    vector<int> nid(m), nprice(m);
    for (int i = 0; i < m; ++i) { nid[i] = ids[ord[i]]; nprice[i] = price[ord[i]]; }
    ids = nid; price = nprice;

    unordered_map<int, int> idx;
    for (int i = 0; i < m; ++i) idx[ids[i]] = i;

    vector<vector<char>> conflict(m, vector<char>(m, 0));
    for (auto& t : tips) {
        auto a = idx.find(t.first), b = idx.find(t.second);
        if (a == idx.end() || b == idx.end()) continue;
        conflict[a->second][b->second] = conflict[b->second][a->second] = 1;
    }

    comp.assign(m, {0ULL, 0ULL});
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < m; ++j) {
            if (i == j || conflict[i][j]) continue;
            comp[i][j >> 6] |= 1ULL << (j & 63);
        }

    ull P[2] = {0ULL, 0ULL};
    for (int i = 0; i < m; ++i) P[i >> 6] |= 1ULL << (i & 63);
    expand(P, 0, 0);

    vector<int> out;
    for (int v : curBest) out.push_back(ids[v]);
    sort(out.begin(), out.end());
    printf("%d\n", (int)out.size());
    for (size_t i = 0; i < out.size(); ++i) printf(i ? " %03d" : "%03d", out[i]);
    printf("\n%d\n", bestPrice);
    return 0;
}
