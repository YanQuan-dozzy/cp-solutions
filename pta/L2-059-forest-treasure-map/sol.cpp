#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    // 节点 1..n-1，根（入口 100）在输入中用 0 表示
    vector<int> parent(n, -1), wt(n, 0);
    vector<vector<int>> child(n);
    for (int i = 1; i < n; ++i) {
        int j, s;
        scanf("%d %d", &j, &s);
        parent[i] = j;          // j == 0 表示根
        wt[i] = s;
        child[j].push_back(i);
    }

    // 自顶向下计算根到每个节点的瓶颈（路径最小安全系数）
    const int INF = INT_MAX;
    vector<int> bottle(n, 0);
    bottle[0] = INF;
    vector<int> stk{0};
    while (!stk.empty()) {
        int u = stk.back(); stk.pop_back();
        for (int v : child[u]) {
            bottle[v] = min(bottle[u], wt[v]);
            stk.push_back(v);
        }
    }

    // 藏宝地 = 叶子节点（无子节点）
    int best = -1;
    vector<int> ans;
    for (int i = 1; i < n; ++i) {
        if (child[i].empty()) {
            if (bottle[i] > best) { best = bottle[i]; ans.clear(); ans.push_back(i); }
            else if (bottle[i] == best) ans.push_back(i);
        }
    }

    sort(ans.begin(), ans.end());   // 样例为升序；若判题要降序改成 greater<int>()

    printf("%d\n", best);
    for (size_t i = 0; i < ans.size(); ++i) {
        if (i) printf(" ");
        printf("%d", ans[i]);
    }
    printf("\n");
    return 0;
}
