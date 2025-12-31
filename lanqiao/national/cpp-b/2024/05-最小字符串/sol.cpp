// 蓝桥杯 2024 国赛 C/C++ B 组 · E · 最小字符串
// 题意：把给定的 M 个小写字母任意插入原串 S，使得到的字符串字典序最小。
// 做法：先把待插入字母排序，再与 S 做双路归并——每次取当前较小的一方；
//       相等时优先取 S 当前字符（不影响字典序最优性）。
// 复杂度：排序 O(M log M)，归并 O(N+M)；N,M≤1e5。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    string s, t;
    cin >> n >> m >> s >> t;

    sort(t.begin(), t.end());

    string ans;
    ans.reserve(n + m);
    int p = 0, q = 0;
    while (p < n && q < m) {
        if (s[p] <= t[q]) ans.push_back(s[p++]);
        else ans.push_back(t[q++]);
    }
    while (p < n) ans.push_back(s[p++]);
    while (q < m) ans.push_back(t[q++]);

    cout << ans << "\n";
    return 0;
}
