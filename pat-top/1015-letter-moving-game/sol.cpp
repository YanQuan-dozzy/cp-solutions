#include <bits/stdc++.h>
using namespace std;

// 最少移动次数 = |S| - （T 的连续子串中最长的、同时是 S 子序列的长度）
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s, t;
    if (!(cin >> s)) return 0;
    cin >> t;

    int n = (int)s.size();
    int best = 0;
    for (int start = 0; start < (int)t.size(); ++start) {
        int pos = 0;                      // 在 s 中下一个可用的起点
        int len = 0;
        for (int i = start; i < (int)t.size(); ++i) {
            // 贪心：在 s[pos..] 里找 t[i] 的最早出现
            while (pos < n && s[pos] != t[i]) ++pos;
            if (pos == n) break;
            ++pos;
            ++len;
        }
        best = max(best, len);
    }

    printf("%d\n", n - best);
    return 0;
}
