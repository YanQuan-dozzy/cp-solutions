// 蓝桥杯 2024 国赛 研究生组 · V · 深度优先搜索
// 合法 DFS 先序深度序列的判定：
//   首项必须为 0；对 i≥2，新结点要么是当前结点的孩子（深度 = 上一深度+1），
//   要么回溯到某个栈上祖先再访问其孩子，深度 d 满足 1 ≤ d ≤ 上一深度+1。
// （深度 0 只有根结点，只能出现一次。）
// DP：dp[d] 表示处理到当前位置、结束在深度 d 的方案数。
// 固定值 v：dp'[v] = Σ_{e≥v-1} dp[e]；填 -1：dp'[d] = Σ_{e≥d-1} dp[e]，d=1..max+1。
// 本实现为 O(n²) 后缀和 DP，可过 n≤300 的 50% 数据。
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n);
    for (int &x : a) cin >> x;

    vector<long long> dp(n + 2, 0);
    if (a[0] == 0 || a[0] == -1) dp[0] = 1;
    else { cout << 0 << "\n"; return 0; }

    int maxD = 0;
    for (int i = 1; i < n; ++i) {
        vector<long long> suf(n + 2, 0);
        for (int d = maxD; d >= 0; --d)
            suf[d] = (suf[d + 1] + dp[d]) % MOD;

        vector<long long> ndp(n + 2, 0);
        vector<int> targets;
        if (a[i] == -1) {
            for (int d = 1; d <= maxD + 1; ++d) targets.push_back(d);
        } else {
            targets.push_back(a[i]);
        }
        for (int d : targets) {
            if (d < 1 || d > n + 1) continue;
            int e = max(0, d - 1);
            ndp[d] = suf[e];
        }
        dp.swap(ndp);
        maxD = min(n, maxD + 1);
    }

    long long ans = 0;
    for (int d = 0; d <= maxD; ++d) ans = (ans + dp[d]) % MOD;
    cout << ans << "\n";
    return 0;
}
