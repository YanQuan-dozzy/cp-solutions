#include <bits/stdc++.h>
using namespace std;

// 判据：从起点出发的每一条「走到不能再走」的简单路径都必须停在 ROM。
// 同时统计从起点到 ROM 的简单路径条数。
int N, K;
vector<vector<int>> g;
bool reach[32], used[4096];
long long ways = 0;
int sId, romId;
bool allEndAtRom = true;

void dfs(int u, unsigned vis) {
    bool moved = false;
    for (int v : g[u]) {
        if (vis >> v & 1) continue;
        moved = true;
        dfs(v, vis | (1u << v));
        if (!allEndAtRom) return;
    }
    if (!moved) {                     // 极大路径的终点
        if (u == romId) ++ways;
        else allEndAtRom = false;
    }
}

int main() {
    if (scanf("%d %d", &N, &K) != 2) return 0;
    char buf[16];
    scanf("%s", buf);
    string start = buf;

    vector<pair<string, string>> edges(K);
    vector<string> names{start};
    for (auto& e : edges) {
        char a[8], b[8];
        scanf("%s %s", a, b);
        e = {a, b};
        names.push_back(a);
        names.push_back(b);
    }
    sort(names.begin(), names.end());
    names.erase(unique(names.begin(), names.end()), names.end());
    auto id = [&](const string& s) {
        return int(lower_bound(names.begin(), names.end(), s) - names.begin());
    };

    int n = (int)names.size();
    g.assign(n, {});
    for (auto& e : edges) {
        int u = id(e.first), v = id(e.second);
        g[u].push_back(v);
        g[v].push_back(u);
    }
    sId = id(start);
    romId = id("ROM");

    dfs(sId, 1u << sId);
    printf("%s\n%lld\n", allEndAtRom ? "Yes" : "No", ways);
    return 0;
}
