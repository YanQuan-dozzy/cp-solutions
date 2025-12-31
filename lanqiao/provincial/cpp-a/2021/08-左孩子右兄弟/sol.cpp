// 蓝桥杯 2021 省赛 C/C++ A 组 · H · 左孩子右兄弟
// 题意：多叉树转成「左孩子右兄弟」二叉树，子结点顺序任意，问能得到的最大高度（边数，单结点高 0）。
// 做法：树形 DP。设 cnt[u] 为 u 的儿子数，dp[u] 为以 u 为根转化后的最大高度，则
//       dp[u] = cnt[u] + max(dp[v])（儿子 v 排在最右侧，其余 cnt[u]-1 个兄弟层层挂在路径上），
//       叶子 dp = 0。因为父亲编号小于儿子编号，从 N 逆序扫一遍即可自底向上算。
// 复杂度：O(N)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> par(N + 1, 0), cnt(N + 1, 0), best(N + 1, 0), dp(N + 1, 0);
    for (int i = 2; i <= N; ++i) cin >> par[i];
    for (int v = N; v >= 1; --v) {
        dp[v] = cnt[v] ? best[v] + cnt[v] : 0;
        if (v > 1) {
            int p = par[v];
            ++cnt[p];
            best[p] = max(best[p], dp[v]);
        }
    }
    cout << dp[1] << '\n';
    return 0;
}
