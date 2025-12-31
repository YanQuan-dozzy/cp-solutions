#include <bits/stdc++.h>
using namespace std;

int N, K;
vector<vector<int>> g;
vector<int> vis;
vector<char> canReach;
long long ways = 0;
int romId = -1;

// 统计从 s 到 ROM 的简单路径条数（保证 ≤ 1e6）
void dfs(int u, int rom) {
    if (u == rom) { ++ways; return; }
    for (int v : g[u]) {
        if (vis[v] || !canReach[v]) continue;   // 到不了 ROM 的分支直接剪掉
        vis[v] = 1;
        dfs(v, rom);
        vis[v] = 0;
    }
}

int main() {
    if (scanf("%d %d", &N, &K) != 2) return 0;
    char buf[8];
    scanf("%s", buf);
    string start = buf;

    vector<pair<string, string>> edges(K);
    vector<string> names;
    names.push_back(start);
    for (auto& e : edges) {
        char a[8], b[8];
        scanf("%s %s", a, b);
        e = {a, b};
        names.push_back(a); names.push_back(b);
    }
    sort(names.begin(), names.end());
    names.erase(unique(names.begin(), names.end()), names.end());
    auto id = [&](const string& s) { return int(lower_bound(names.begin(), names.end(), s) - names.begin()); };

    int n = (int)names.size();
    g.assign(n, {});
    for (auto& e : edges) {
        int u = id(e.first), v = id(e.second);
        g[u].push_back(v);
        g[v].push_back(u);
    }
    int s = id(start), rom = id("ROM");
    romId = rom;

    // 可达性：从起点能到的点，必须都能回到 ROM
    vector<char> reach(n, 0);
    {
        vector<int> st{s};
        reach[s] = 1;
        while (!st.empty()) {
            int u = st.back(); st.pop_back();
            for (int v : g[u]) if (!reach[v]) { reach[v] = 1; st.push_back(v); }
        }
    }
    vector<char> toRom(n, 0);
    {
        vector<int> st{rom};
        toRom[rom] = 1;
        while (!st.empty()) {
            int u = st.back(); st.pop_back();
            for (int v : g[u]) if (!toRom[v]) { toRom[v] = 1; st.push_back(v); }
        }
    }
    canReach = toRom;
    // 判「Yes」：每条能从起点走到的边，都必须落在某条 起点→ROM 的简单路径上。
    // 用「去掉一个端点后还能不能连通」来近似判定简单路径的存在性（N ≤ 20，直接 BFS）。
    auto canReachAvoid = [&](int src, int dst, int ban) {
        if (src == ban || dst == ban) return false;
        vector<char> seen(n, 0);
        vector<int> st{src};
        seen[src] = 1;
        while (!st.empty()) {
            int u = st.back(); st.pop_back();
            for (int v : g[u]) {
                if (v == ban || seen[v]) continue;
                seen[v] = 1;
                st.push_back(v);
            }
        }
        return (bool)seen[dst];
    };

    bool yes = true;
    for (auto& e : edges) {
        int u = id(e.first), v = id(e.second);
        if (!reach[u] && !reach[v]) continue;      // 起点根本走不到这条边
        bool usable =
            (canReachAvoid(s, u, v) && canReachAvoid(v, rom, u)) ||
            (canReachAvoid(s, v, u) && canReachAvoid(u, rom, v));
        if (!usable) { yes = false; break; }
    }

    vis.assign(n, 0);
    vis[s] = 1;
    dfs(s, rom);

    printf("%s\n%lld\n", yes ? "Yes" : "No", ways);
    return 0;
}
