// 蓝桥杯 2024 省赛 C/C++ C 组 · H · 回文字符串
//
// 题意：只能往 S 前面添加字符 l / q / b，问能否变成回文串。
// 做法：设前面补了 k 个字符，最终串 T 长度 n+k。回文条件 T[x] = T[n+k-1-x] 中令 x = k+i（落在 S 上），
//       得到：当镜像是 S 内字符时要求对称相等，当镜像落在补的部分时对应字符必须是 l/q/b。
//       整理后：需要找一个长度 L（0<=L<=n），使得 S 的前 L 个字符本身回文，
//       且 S 的第 L..n-1 个字符（后缀）全在 {l,q,b} 中。
//       「前缀 L 回文」用 Z 函数：把 S + '#' + reverse(S) 拼起来，查后缀匹配长度即可。
// 复杂度：O(n)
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
