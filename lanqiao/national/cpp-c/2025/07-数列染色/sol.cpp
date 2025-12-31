// 蓝桥杯 2025 国赛 C/C++ C 组 · G · 数列染色
// 洛谷 P12882  https://www.luogu.com.cn/problem/P12882
// 题意：首尾已染黑，相邻两个黑格之间最多隔 k 个白格，求所有黑格数值和的最小值。
// 做法：dp[i] 表示以 i 为最后一个黑格的最小和；前驱 j 满足 i-(k+1) ≤ j < i。
//       单调队列维护窗口内 dp[j] 最小值，O(n)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<long long> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];

    vector<long long> dp(n + 1, 0);
    deque<int> dq;
    dp[1] = a[1];
    dq.push_back(1);

    for (int i = 2; i <= n; ++i) {
        while (!dq.empty() && dq.front() < i - (k + 1)) dq.pop_front();
        dp[i] = a[i] + dp[dq.front()];
        while (!dq.empty() && dp[dq.back()] >= dp[i]) dq.pop_back();
        dq.push_back(i);
    }

    cout << dp[n] << "\n";
    return 0;
}
