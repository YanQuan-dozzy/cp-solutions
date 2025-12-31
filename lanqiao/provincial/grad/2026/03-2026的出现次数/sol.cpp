// 蓝桥杯 2026 省赛 研究生组 · C · 2026 的出现次数
//
// 题意：串只含 0/2/6，可反复把子串 "202" 换成 "6"，求最终串里 "2026" 最多出现几次。
// 做法：折叠 = 原串上一组不相交的三连块。按位置 DP：
//       dp[i][j] = 处理完前 i 个字符、已匹配 "2026" 前 j 个字符时的最大次数。
//       转移：取原字符（i+1）或折叠 "202"(i+3)，追加字符按 KMP 自动机走（模式无 border）。
// 复杂度：O(n)
#include <bits/stdc++.h>
using namespace std;

static const string PAT = "2026";

static int goState(int j, char c) {
    string t = PAT.substr(0, j) + c;
    for (int k = min((int)t.size(), 4); k >= 1; --k)
        if (t.compare(t.size() - k, k, PAT, 0, k) == 0) return k;
    return 0;
}

int main() {
    string s;
    if (!(cin >> s)) return 0;
    int n = (int)s.size();
    const int NEG = -1000000000;
    vector<array<int, 4>> dp(n + 1);
    for (auto& row : dp) row = {NEG, NEG, NEG, NEG};
    dp[0][0] = 0;

    int g[4][128];
    for (int j = 0; j < 4; ++j)
        for (char c : string("026")) g[j][(int)c] = goState(j, c);

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < 4; ++j) {
            int cur = dp[i][j];
            if (cur == NEG) continue;
            int k = g[j][(int)s[i]];
            int add = (k == 4 ? 1 : 0), nk = (k == 4 ? 0 : k);
            dp[i + 1][nk] = max(dp[i + 1][nk], cur + add);
            if (i + 3 <= n && s.compare(i, 3, "202") == 0) {
                int k2 = g[j][(int)'6'];
                int add2 = (k2 == 4 ? 1 : 0), nk2 = (k2 == 4 ? 0 : k2);
                dp[i + 3][nk2] = max(dp[i + 3][nk2], cur + add2);
            }
        }
    }
    int ans = 0;
    for (int j = 0; j < 4; ++j) ans = max(ans, dp[n][j]);
    printf("%d\n", ans);
    return 0;
}
