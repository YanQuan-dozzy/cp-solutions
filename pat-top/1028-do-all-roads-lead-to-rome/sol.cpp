#include <bits/stdc++.h>
using namespace std;

// 1028 Do All Roads Lead to Rome
//
// 两件事：
//   1) 统计「起点 -> ROM」的简单路径条数（到 ROM 就停，不再往外走）；
//   2) 判断「起点出发能走到的每一处，是否都落在某条 起点 -> ROM 的路线」上。
//
// 做法：先反向 BFS 求出 canRom[v]（v 能否走到 ROM），用来剪掉永远到不了终点的分支；
// 再从起点 DFS 枚举所有 起点 -> ROM 的简单路径，把路径上的点标记下来；搜索结束后，
// 凡是从起点可达（且不把 ROM 当跳板）却没被标记的点，就说明存在走不到罗马的路线 → No。
// 路径条数保证 <= 1e6，N <= 20。

int n, K;
vector<vector<int>> g;
char canRom[32];
char reach[32];                  // 起点可到达（不把 ROM 当跳板）
char onRomanRoad[32];            // 出现在某条 起点->ROM 简单路径上的点
long long ways = 0;
int sId, romId = -1;

int path[32], plen = 0;          // 当前路径（path[0] 是起点）

void dfs(int u, unsigned vis) {
    for (int v : g[u]) {
        if (vis >> v & 1) continue;
        if (!canRom[v]) continue;          // 走到这里就永远到不了 ROM，剪掉
        if (v == romId) {                  // 到终点：计数 + 标记整条路径
            ++ways;
            for (int i = 0; i < plen; ++i) onRomanRoad[path[i]] = 1;
            onRomanRoad[romId] = 1;
            continue;                      // 到 ROM 就停
        }
        path[plen++] = v;
        dfs(v, vis | (1u << v));
        --plen;
    }
}

int main() {
    if (scanf("%d %d", &n, &K) != 2) return 0;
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
    names.push_back("ROM");
    sort(names.begin(), names.end());
    names.erase(unique(names.begin(), names.end()), names.end());
    auto id = [&](const string& s) {
        return int(lower_bound(names.begin(), names.end(), s) - names.begin());
    };

    int V = (int)names.size();
    g.assign(V, {});
    for (auto& e : edges) {
        int u = id(e.first), v = id(e.second);
        g[u].push_back(v);
        g[v].push_back(u);
    }
    sId = id(start);
    romId = id("ROM");

    // canRom：从 ROM 出发在整张图上 BFS
    {
        vector<int> q{romId};
        canRom[romId] = 1;
        for (size_t i = 0; i < q.size(); ++i)
            for (int v : g[q[i]])
                if (!canRom[v]) { canRom[v] = 1; q.push_back(v); }
    }

    // reach：从起点出发能到达的点（ROM 是终点，不从它继续扩展）
    {
        vector<int> q{sId};
        reach[sId] = 1;
        for (size_t i = 0; i < q.size(); ++i) {
            int u = q[i];
            if (u == romId) continue;
            for (int v : g[u])
                if (!reach[v]) { reach[v] = 1; q.push_back(v); }
        }
    }

    if (canRom[sId]) {
        path[plen++] = sId;
        dfs(sId, 1u << sId);
        --plen;
    }

    bool allLeadToRome = true;
    for (int v = 0; v < V; ++v)
        if (reach[v] && !onRomanRoad[v]) { allLeadToRome = false; break; }

    printf("%s\n%lld\n", allLeadToRome ? "Yes" : "No", ways);
    return 0;
}
