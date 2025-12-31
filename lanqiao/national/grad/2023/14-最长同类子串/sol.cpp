// 蓝桥杯 2023 国赛 研究生组 · N · 最长同类子串
// 题意：两串等长同构（pattern 等价）的最长公共子串长度。
// 做法：典范编码——把字符映射为其首次出现序号；两串同构当且仅当典范编码相同。
//       枚举长度 L，分别编码 S、T 的所有长度 L 窗口，取首个存在交集的 L。
// 说明：本实现为 O(n^2·L) 暴力配对，可通过样例；1e5 规模需滚动哈希优化。
#include <bits/stdc++.h>
using namespace std;

string canon(const string& s) {
    unordered_map<char, int> mp;
    string r;
    int nxt = 0;
    for (char c : s) {
        if (!mp.count(c)) mp[c] = nxt++;
        r += char('0' + mp[c]);
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S, T;
    cin >> S >> T;

    int ans = 0;
    int lim = min(S.size(), T.size());
    for (int L = lim; L >= 1; --L) {
        unordered_set<string> ss;
        for (int i = 0; i + L <= (int)S.size(); ++i)
            ss.insert(canon(S.substr(i, L)));
        bool hit = false;
        for (int j = 0; j + L <= (int)T.size(); ++j) {
            if (ss.count(canon(T.substr(j, L)))) { hit = true; break; }
        }
        if (hit) { ans = L; break; }
    }
    cout << ans << "\n";
    return 0;
}
