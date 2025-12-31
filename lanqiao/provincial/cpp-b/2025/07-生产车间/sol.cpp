// 蓝桥杯 2025 省赛 C/C++ B 组 · G · 生产车间
// 树上"存在性背包"：删一些结点使每个结点收到的材料都不超过加工上限，
// 求根最多能打包多少成品。
// f[u] 记为 u 的子树能向父结点送出的材料量的所有可能取值（bitset 表示），
// 叶结点只有 {0, w_u}；非叶结点把所有儿子的取值各自"整取一次"做背包合并，并截掉 >w_u 的。
// 答案即 f[1] 中最大的可达值。
// 复杂度 O(n·w²/64)（w≤1000，bitset 背包）。
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1005;
const int MAXW = 1005;

int n, w[MAXN];
vector<int> adj[MAXN];
static bitset<MAXW> f[MAXN];

void dfs(int u, int p) {
    bool leaf = true;
    for (int v : adj[u]) if (v != p) leaf = false;
    f[u].reset();
    f[u][0] = 1;
    if (leaf) {
        if (w[u] < MAXW) f[u][w[u]] = 1;
        return;
    }
    bitset<MAXW> bag;
    bag[0] = 1;
    for (int v : adj[u]) {
        if (v == p) continue;
        dfs(v, u);
        bitset<MAXW> nb;                 // 背包：本儿子要么整棵删掉(取 0)，要么送出 f[v] 的某个可达值
        for (int x = 0; x <= w[v]; ++x)
            if (f[v][x]) nb |= (bag << x);
        for (int x = w[u] + 1; x < MAXW; ++x) nb[x] = 0;   // 超过 u 的加工上限就用不了
        bag = nb;
    }
    f[u] = bag;
}

int main() {
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i) scanf("%d", &w[i]);
    for (int i = 1; i < n; ++i) {
        int x, y;
        scanf("%d %d", &x, &y);
        adj[x].push_back(y);
        adj[y].push_back(x);
    }
    dfs(1, 0);
    int ans = 0;
    for (int x = 0; x <= w[1]; ++x)
        if (f[1][x]) ans = x;
    printf("%d\n", ans);
    return 0;
}
