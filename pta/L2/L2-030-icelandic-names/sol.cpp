#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    unordered_map<string, int> idOf;
    vector<string> given(n + 1), sur(n + 1);
    vector<int> par(n + 1, 0), gender(n + 1, 0); // 1 male, 0 female

    for (int i = 1; i <= n; ++i) {
        char g[32], s[32];
        scanf("%31s %31s", g, s);
        string givenName = g, surname = s;
        given[i] = givenName;
        sur[i] = surname;
        idOf[givenName] = i;
        int len = (int)surname.size();
        bool viking = false;
        if (len >= 4 && surname.substr(len - 4) == "sson") { gender[i] = 1; viking = true; }
        else if (len >= 7 && surname.substr(len - 7) == "sdottir") { gender[i] = 0; viking = true; }
        else gender[i] = (surname.back() == 'm') ? 1 : 0;
        if (viking) {
            string father = surname.substr(0, len - (gender[i] ? 4 : 7));
            auto it = idOf.find(father);
            // 父亲可能还没读入，留到第二阶段处理
        }
        // 记录父亲的名，稍后统一映射
        given[i] = givenName;
        sur[i] = surname;
    }
    // 第二阶段：建立父亲指针（此时所有人已读入）
    for (int i = 1; i <= n; ++i) {
        int len = (int)sur[i].size();
        if (len >= 4 && sur[i].substr(len - 4) == "sson") {
            string father = sur[i].substr(0, len - 4);
            auto it = idOf.find(father);
            if (it != idOf.end()) par[i] = it->second;
        } else if (len >= 7 && sur[i].substr(len - 7) == "sdottir") {
            string father = sur[i].substr(0, len - 7);
            auto it = idOf.find(father);
            if (it != idOf.end()) par[i] = it->second;
        }
    }

    // depth + 倍增
    vector<int> depth(n + 1, -1);
    for (int i = 1; i <= n; ++i) {
        if (depth[i] >= 0) continue;
        vector<int> path;
        int u = i;
        while (u != 0 && depth[u] < 0) { path.push_back(u); u = par[u]; }
        int d = (u == 0 ? -1 : depth[u]);
        for (int k = (int)path.size() - 1; k >= 0; --k) depth[path[k]] = ++d;
    }
    const int LOG = 18;
    vector<vector<int>> up(LOG, vector<int>(n + 1, 0));
    for (int i = 1; i <= n; ++i) up[0][i] = par[i];
    for (int k = 1; k < LOG; ++k)
        for (int i = 1; i <= n; ++i) up[k][i] = up[k - 1][up[k - 1][i]];

    auto lift = [&](int x, int d) {
        for (int k = 0; k < LOG; ++k) if ((d >> k) & 1) x = up[k][x];
        return x;
    };
    auto isAncestor = [&](int a, int b) -> bool {
        if (a == 0 || b == 0) return false;
        if (depth[a] > depth[b]) return false;
        return lift(b, depth[b] - depth[a]) == a;
    };

    int m;
    scanf("%d", &m);
    while (m--) {
        char g1[32], s1[32], g2[32], s2[32];
        scanf("%31s %31s %31s %31s", g1, s1, g2, s2);
        auto it1 = idOf.find(g1);
        auto it2 = idOf.find(g2);
        if (it1 == idOf.end() || it2 == idOf.end()) { puts("NA"); continue; }
        int a = it1->second, b = it2->second;
        if (gender[a] == gender[b]) { puts("Whatever"); continue; }

        bool no = false;
        int x = a;
        for (int d = 0; d <= 3 && x != 0; ++d) {
            if (isAncestor(x, b)) { no = true; break; }
            x = par[x];
        }
        if (!no) {
            int y = b;
            for (int d = 0; d <= 3 && y != 0; ++d) {
                if (isAncestor(y, a)) { no = true; break; }
                y = par[y];
            }
        }
        puts(no ? "No" : "Yes");
    }
    return 0;
}
