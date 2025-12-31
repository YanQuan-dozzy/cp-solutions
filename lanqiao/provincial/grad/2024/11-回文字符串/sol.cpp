// 蓝桥杯 2024 省赛 研究生组 · K · 回文字符串
//
// 题意：只能在 S 前面追加 l / q / b，问能否变成回文串。（与 2024 省赛 C 组 H 题同题）
// 做法：T = P + S 回文 ⇔ P = reverse(B) 且 A 回文，其中 S = A + B。P 只能用 l/q/b，
//       所以 B 的每个字符都必须属于 {l,q,b}。于是
//         可行 ⇔ 存在 L 使 S 的前 L 个字符回文，且 S[L..] 全在 {l,q,b} 中。
//       「前缀 L 回文」用 Z 函数：S + '#' + reverse(S)，位置 2n+1-L 的 Z 值 >= L。
// 复杂度：O(|S|)
#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        string s;
        cin >> s;
        int n = (int)s.size();
        auto allowed = [](char c) { return c == 'l' || c == 'q' || c == 'b'; };

        vector<char> sufOk(n + 1, 1);
        for (int i = n - 1; i >= 0; --i) sufOk[i] = sufOk[i + 1] && allowed(s[i]);

        string r(s.rbegin(), s.rend());
        string t = s + "#" + r;
        int N = (int)t.size();
        vector<int> Z(N, 0);
        int l = 0, rr = 0;
        for (int i = 1; i < N; ++i) {
            if (i < rr) Z[i] = min(rr - i, Z[i - l]);
            while (i + Z[i] < N && t[Z[i]] == t[i + Z[i]]) ++Z[i];
            if (i + Z[i] > rr) { l = i; rr = i + Z[i]; }
        }

        bool ok = false;
        for (int L = n; L >= 0 && !ok; --L) {
            bool pal = (L == 0) || (Z[2 * n + 1 - L] >= L);
            if (pal && sufOk[L]) ok = true;
        }
        puts(ok ? "Yes" : "No");
    }
    return 0;
}
