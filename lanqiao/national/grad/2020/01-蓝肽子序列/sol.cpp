#include <bits/stdc++.h>
using namespace std;

// 蓝肽子序列：先把字符串切成"蓝肽"（一个大写字母 + 紧跟的小写字母串），
// 再对两个蓝肽序列求最长公共子序列长度
static vector<string> split(const string &s) {
    vector<string> out;
    for (size_t i = 0; i < s.size();) {
        size_t j = i + 1;
        while (j < s.size() && islower((unsigned char)s[j])) ++j;
        out.push_back(s.substr(i, j - i));
        i = j;
    }
    return out;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s1, s2;
    cin >> s1 >> s2;
    vector<string> a = split(s1), b = split(s2);
    int n = a.size(), m = b.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j) {
            if (a[i - 1] == b[j - 1]) dp[i][j] = dp[i - 1][j - 1] + 1;
            else dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
        }
    cout << dp[n][m] << '\n';
    return 0;
}
