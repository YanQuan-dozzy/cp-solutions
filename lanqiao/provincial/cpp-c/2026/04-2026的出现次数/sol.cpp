// 蓝桥杯 2026 省赛 C/C++ C 组 · D · 2026的出现次数
//
// 题意：字符串只含 0/2/6，可任意次把子串 "202" 替换成 "6"，求最终串里 "2026" 出现次数最多是多少。
// 做法：把「替换」看成把 202 折叠成一个 6。按原串从左到右做 DP：
//       dp[i][j] = 处理完前 i 个字符、当前「已匹配 2026 的最长前缀长度」为 j 时的最大出现次数。
//       每个位置有两种走法：取一个原字符（i+1），或折叠 "202"（i+3，追加一个 '6'）。
//       追加字符用 KMP 式转移（模式串无 border，匹配成功后状态归 0）。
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

    static int g[4][128];
    for (int j = 0; j < 4; ++j)
        for (char c : string("026")) g[j][(int)c] = goState(j, c);

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < 4; ++j) {
            int cur = dp[i][j];
            if (cur == NEG) continue;
            // 取原字符
            int k = g[j][(int)s[i]];
            int add = (k == 4 ? 1 : 0), nk = (k == 4 ? 0 : k);
            dp[i + 1][nk] = max(dp[i + 1][nk], cur + add);
            // 折叠 "202"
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
