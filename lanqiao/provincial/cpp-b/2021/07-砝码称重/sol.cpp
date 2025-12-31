// 蓝桥杯 2021 省赛 B 组 G · 砝码称重
//
// 题意：N 个砝码，可以放在天平任意一侧，问能称出多少种不同的正重量。
// 做法：可达性 DP。dp[w] 表示重量 w 能否被称出。
//   每加入一个砝码 wi：
//     新可达 = 旧可达 ∪ {w + wi} ∪ {|w - wi|}
//   后者对应「砝码放在物体同侧」的情形。
//   N <= 100、总重 <= 1e5，O(N * sum) = 1e7，够用。
//
//   注意必须用「备份上一轮」的方式更新，不能原地修改（否则一个砝码会被用多次）。
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> w(n);
    int sum = 0;
    for (int i = 0; i < n; ++i) { scanf("%d", &w[i]); sum += w[i]; }

    vector<char> dp(sum + 1, 0);
    dp[0] = 1;
    int cur = 0;

    for (int i = 0; i < n; ++i) {
        vector<char> nd = dp;                       // 不用这个砝码
        for (int j = 0; j <= cur; ++j)
            if (dp[j]) {
                nd[j + w[i]] = 1;                   // 放对侧
                nd[abs(j - w[i])] = 1;              // 放同侧
            }
        cur += w[i];
        dp.swap(nd);
    }

    int ans = 0;
    for (int j = 1; j <= sum; ++j) ans += dp[j];
    printf("%d\n", ans);
    return 0;
}
