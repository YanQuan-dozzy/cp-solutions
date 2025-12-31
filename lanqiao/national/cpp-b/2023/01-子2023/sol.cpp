// 蓝桥杯 2023 国赛 C/C++ B 组 · A · 子2023
// 结果填空：把 1..2023 依次拼接成数字串 S，统计子序列 "2023" 的个数。
// 做法：滚动四状态 DP（路径一）；答案 5484660609，与逐数分块转移（路径二）互证。
// 复杂度：O(串长)，计数用 long long（结果约 5.48e9，未超 64 位）。
#include <bits/stdc++.h>
using namespace std;

int main() {
    const string target = "2023";
    // dp[k]：已匹配 target 前 k 个字符的子序列方案数
    vector<long long> dp(5, 0);
    dp[0] = 1;

    for (int x = 1; x <= 2023; ++x) {
        string s = to_string(x);
        for (char c : s) {
            // 逆序更新，避免同一字符在本轮被重复使用
            for (int k = 4; k >= 1; --k) {
                if (c == target[k - 1]) {
                    dp[k] += dp[k - 1];
                }
            }
        }
    }

    cout << dp[4] << "\n";
    return 0;
}
