#include <bits/stdc++.h>
using namespace std;

int m;
vector<vector<int>> adj;          // 冲突图
vector<int> price;
vector<char> alive;
vector<int> cur, bestSet;
int bestSize = -1, bestPrice = INT_MAX;

// 当前可选顶点里，度数（在可选集合内）最大的那个
int pickVertex() {
    int best = -1, deg = -1;
    for (int v = 0; v < m; ++v) {
        if (!alive[v]) continue;
        int d = 0;
        for (int u : adj[v]) if (alive[u]) ++d;
        if (d > deg) { deg = d; best = v; }
    }
    return best;
}

void dfs(int chosen, int chosenPrice, int avail) {
    if (chosen + avail < bestSize) return;
    if (chosen + avail == bestSize && chosenPrice >= bestPrice) return;

    if (avail == 0) {
        if (chosen > bestSize || (chosen == bestSize && chosenPrice < bestPrice)) {
            bestSize = chosen;
            bestPrice = chosenPrice;
            bestSet = cur;
        }
        return;
    }

    int v = pickVertex();
    if (v < 0) return;

    // 分支 1：选 v —— 把 v 的邻居全部移出可选集合
    vector<int> removed;
    alive[v] = 0; removed.push_back(v);
    int gone = 1;
    for (int u : adj[v]) if (alive[u]) { alive[u] = 0; removed.push_back(u); ++gone; }
    cur.push_back(v);
    dfs(chosen + 1, chosenPrice + price[v], avail - gone);
    cur.pop_back();
    for (int x : removed) alive[x] = 1;

    // 分支 2：不选 v
    alive[v] = 0;
    dfs(chosen, chosenPrice, avail - 1);
    alive[v] = 1;
}

int main() {
    int n;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<pair<int, int>> tips(n);
    for (auto& p : tips) scanf("%d %d", &p.first, &p.second);

    vector<int> ids(m);
    price.assign(m, 0);
    for (int i = 0; i < m; ++i) scanf("%d %d", &ids[i], &price[i]);

    // 只有出现在篮子里的水果才参与
    unordered_map<int, int> idx;
    for (int i = 0; i < m; ++i) idx[ids[i]] = i;
    adj.assign(m, {});
    for (auto& p : tips) {
        auto a = idx.find(p.first), b = idx.find(p.second);
        if (a == idx.end() || b == idx.end()) continue;
        adj[a->second].push_back(b->second);
        adj[b->second].push_back(a->second);
    }

    alive.assign(m, 1);
    dfs(0, 0, m);

    vector<int> res;
    for (int v : bestSet) res.push_back(ids[v]);
    sort(res.begin(), res.end());
    printf("%d\n", (int)res.size());
    for (size_t i = 0; i < res.size(); ++i) printf(i ? " %03d" : "%03d", res[i]);
    printf("\n%d\n", bestPrice);
    return 0;
}
