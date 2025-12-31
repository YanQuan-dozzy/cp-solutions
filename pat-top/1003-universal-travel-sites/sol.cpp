#include <bits/stdc++.h>
using namespace std;

struct Dinic {
    struct Edge { int to; long long cap, flow; };
    vector<Edge> e;
    vector<vector<int>> g;
    vector<int> lv, it;

    explicit Dinic(int n) : g(n), lv(n), it(n) {}

    void addEdge(int u, int v, long long c) {
        g[u].push_back((int)e.size()); e.push_back({v, c, 0});
        g[v].push_back((int)e.size()); e.push_back({u, 0, 0});   // 反向残量边
    }
    bool bfs(int s, int t) {
        fill(lv.begin(), lv.end(), -1);
        queue<int> q; lv[s] = 0; q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int id : g[u]) {
                const Edge& ed = e[id];
                if (ed.cap - ed.flow > 0 && lv[ed.to] < 0) {
                    lv[ed.to] = lv[u] + 1;
                    q.push(ed.to);
                }
            }
        }
        return lv[t] >= 0;
    }
    long long dfs(int u, int t, long long f) {
        if (u == t) return f;
        for (int& i = it[u]; i < (int)g[u].size(); ++i) {
            int id = g[u][i]; Edge& ed = e[id];
            if (ed.cap - ed.flow > 0 && lv[ed.to] == lv[u] + 1) {
                long long d = dfs(ed.to, t, min(f, ed.cap - ed.flow));
                if (d > 0) { ed.flow += d; e[id ^ 1].flow -= d; return d; }
            }
        }
        return 0;
    }
    long long maxflow(int s, int t) {
        long long res = 0;
        while (bfs(s, t)) {
            fill(it.begin(), it.end(), 0);
            while (long long f = dfs(s, t, LLONG_MAX)) res += f;
        }
        return res;
    }
};

int main() {
    string src, dst; int n;
    if (!(cin >> src >> dst >> n)) return 0;      // 单组数据
    unordered_map<string, int> id;
    auto getId = [&](const string& s) {
        auto it = id.find(s);
        if (it != id.end()) return it->second;
        int v = (int)id.size(); id[s] = v; return v;
    };

    vector<pair<string, string>> es;
    vector<long long> cs;
    for (int i = 0; i < n; ++i) {
        string a, b; long long c;
        cin >> a >> b >> c;
        es.emplace_back(a, b); cs.push_back(c);
    }

    int s = getId(src), t = getId(dst);
    for (auto& p : es) { getId(p.first); getId(p.second); }   // 关键：先注册完所有节点
    Dinic din((int)id.size());
    for (size_t i = 0; i < es.size(); ++i)
        din.addEdge(id[es[i].first], id[es[i].second], cs[i]);

    cout << din.maxflow(s, t) << "\n";
}
