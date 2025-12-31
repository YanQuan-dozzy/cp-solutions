// 蓝桥杯 2025 省赛 第二场 C/C++ A 组 · C · 基因配对
// 题意：统计满足 0<=a<=b<c<=d<n 且两段等长子串逐位相反的 ([(a,b),(c,d)]) 对数。
// 做法：LCP 型 DP。记 lcp[i][j] = 从 i、j 开始 s[i..] 与「s[j..] 取反」的最长公共前缀长度，
//       lcp[i][j] = (s[i] != s[j]) ? lcp[i+1][j+1] + 1 : 0。
//       以 i、j 为两段起点时，合法长度 L 的个数是 min(lcp[i][j], j-i)（还需 a+L-1 < c）。
// 复杂度 O(n^2) 时间、O(n) 空间（滚动两行）；n <= 1000，答案上界约 1.7e8 量级但保险用 long long。
#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    if (!(cin >> s)) return 0;
    int n = (int)s.size();
    vector<int> nxt(n + 2, 0), cur(n + 2, 0);   // nxt = 第 i+1 行
    long long ans = 0;
    for (int i = n - 1; i >= 0; --i) {
        fill(cur.begin(), cur.end(), 0);
        for (int j = n - 1; j > i; --j) {
            cur[j] = (s[i] != s[j]) ? nxt[j + 1] + 1 : 0;
            ans += min(cur[j], j - i);         // 长度 1..min(lcp, j-i)
        }
        swap(cur, nxt);
    }
    cout << ans << "\n";
    return 0;
}
