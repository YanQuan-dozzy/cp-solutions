// 蓝桥杯 2020 省赛 B 组（第二场）H · 子串分值
//
// 题意：f(S) = S 中恰好出现一次的字符个数。给定串 S（n <= 1e5），求所有非空子串的 f 之和。
//
// 做法：贡献法。字符 S[i] 对某个子串「恰好出现一次」有贡献，当且仅当子串包含 i、且不包含
//   i 之前最近的那个相同字符 prev[i]，也不包含 i 之后最近的那个相同字符 next[i]。
//   因此以 i 为「唯一出现的该字符」的子串，左端点有 (i - prev[i]) 种选法，
//   右端点有 (next[i] - i) 种选法，贡献 (i - prev[i]) * (next[i] - i)。
//   答案 = 对 i 求和。
//
// 复杂度 O(n)；答案上界约为 O(n^3 / 常数)，n = 1e5 时约 1.7e14，必须用 long long。
#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    if (!(cin >> s)) return 0;
    int n = (int)s.size();

    vector<int> prev(n), next(n), last(26, -1);
    for (int i = 0; i < n; ++i) {
        prev[i] = last[s[i] - 'a'];
        last[s[i] - 'a'] = i;
    }
    fill(last.begin(), last.end(), n);
    for (int i = n - 1; i >= 0; --i) {
        next[i] = last[s[i] - 'a'];
        last[s[i] - 'a'] = i;
    }

    long long ans = 0;
    for (int i = 0; i < n; ++i)
        ans += 1LL * (i - prev[i]) * (next[i] - i);
    printf("%lld\n", ans);
    return 0;
}
