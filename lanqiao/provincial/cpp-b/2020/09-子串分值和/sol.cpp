// 蓝桥杯 2020 省赛 B 组 I · 子串分值和
//
// 题意：对字符串 S 的每个非空子串求「不同字符个数」，输出所有子串之和。
// 做法：按字符首次出现的位置计数。对位置 i 的字符 c，记它上一次出现的位置为 last[c]，
//   则 s[i] 是「c 在该子串中第一次出现」的子串个数为 (i - last[c]) * (n - i)，
//   每个子串恰好在每个出现过的字符的首次出现位置上被统计一次。
// 复杂度：O(n) 时间，O(|Σ|) 空间。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    if (!(cin >> s)) return 0;
    int n = (int)s.size();
    int last[26];
    fill(last, last + 26, -1);
    long long ans = 0;
    for (int i = 0; i < n; ++i) {
        int c = s[i] - 'a';
        ans += 1LL * (i - last[c]) * (n - i);
        last[c] = i;
    }
    cout << ans << '\n';
    return 0;
}
