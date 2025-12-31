// 蓝桥杯 2023 省赛 C/C++ A 组 · D · 更小的数
// 题意：长度 n <= 5000 的数字串，数出「反转某段连续子串后整体数字变小」的子串选择数。
// 做法：反转 [l,r] 时前缀不变，只需比较 reverse(s[l..r]) 与 s[l..r] 的字典序：
//       先比 s[r] 与 s[l]，相同则内层比 s[r-1] 与 s[l+1]……于是
//       f[l][r] = (s[r] != s[l]) ? sgn(s[r]-s[l]) : f[l+1][r-1]。
//       按 r-l = d 递增填表，f[l][l+d] 只依赖 d-2 那条对角线，用奇偶双缓冲滚动即可。
//       统计 f[l][r] = -1 的区间个数即为答案。
// 复杂度：O(n^2) 时间、O(n) 空间；n = 5000 时约 1.2e7 次转移。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    if (!(cin >> s)) return 0;
    int n = (int)s.size();
    // buf[d & 1][l] = f[l][l+d]，d = 0（单字符区间）全为 0
    vector<signed char> buf[2] = {vector<signed char>(n + 2, 0), vector<signed char>(n + 2, 0)};
    long long ans = 0;
    for (int d = 1; d < n; ++d) {  // d = r - l，从小到大，保证 d-2 已算好
        vector<signed char> &cur = buf[d & 1];      // 这一轮写入
        const vector<signed char> &inner = buf[d & 1];  // 该行此刻装的正是 d-2 的答案
        for (int l = 0; l + d < n; ++l) {
            int r = l + d;
            if (s[r] != s[l]) cur[l] = (s[r] < s[l]) ? -1 : 1;
            else cur[l] = (d >= 2) ? inner[l + 1] : 0;
            if (cur[l] < 0) ++ans;
        }
    }
    cout << ans << '\n';
    return 0;
}
