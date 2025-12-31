// 蓝桥杯 2023 省赛 C/C++ C 组 · D · 填充
//
// 题意：长度 n 的 01 串含 '?'（可填 0/1），求互不重叠的 "00" / "11" 子串最多有多少个。
// 做法：从左往右贪心，相邻两位若能「凑成相等」就立刻配成一对并跳过两位：
//       s[i] == s[i+1]，或任一位是 '?'（把 '?' 填成另一位即可）；
//       否则这一位无法与右边配对，右移一位。路径上的"取边"贪心即最大匹配。
// 复杂度：O(n)
#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    if (!(cin >> s)) return 0;
    int n = (int)s.size(), ans = 0;
    for (int i = 0; i + 1 < n; ) {
        if (s[i] == s[i + 1] || s[i] == '?' || s[i + 1] == '?') {
            ++ans;
            i += 2;
        } else {
            ++i;
        }
    }
    printf("%d\n", ans);
    return 0;
}
