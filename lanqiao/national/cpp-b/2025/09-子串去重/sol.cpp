// 蓝桥杯 2025 国赛 C/C++ B 组 · I · 子串去重
// 题意：两次询问各给一个子串区间，各自“每字符只保留首次出现”，按位置比较不同字符数；
//       长度多出的部分每个位置都记为不同。
// 做法：对 26 个字母分别记录出现下标列表。询问区间内某字母是否出现，用 lower_bound
//       找首个 ≥ L 的位置并判断 ≤ R；按首次出现位置排序拼出去重串，再逐位比较。
// 复杂度：O(26 log |S|) 每询问。
#include <bits/stdc++.h>
using namespace std;

vector<int> pos[26];

string ask(int l, int r) {  // 0 闭区间
    vector<pair<int, char>> v;
    for (int c = 0; c < 26; ++c) {
        auto it = lower_bound(pos[c].begin(), pos[c].end(), l);
        if (it != pos[c].end() && *it <= r)
            v.push_back({*it, char('a' + c)});
    }
    sort(v.begin(), v.end());
    string s;
    for (auto &p : v) s.push_back(p.second);
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    cin >> S;
    for (int i = 0; i < (int)S.size(); ++i)
        pos[S[i] - 'a'].push_back(i);

    int m;
    cin >> m;
    while (m--) {
        int la, ra, lb, rb;
        cin >> la >> ra >> lb >> rb;
        string sa = ask(la - 1, ra - 1);
        string sb = ask(lb - 1, rb - 1);
        int ans = 0;
        for (int i = 0; i < (int)min(sa.size(), sb.size()); ++i)
            if (sa[i] != sb[i]) ++ans;
        ans += abs((int)sa.size() - (int)sb.size());
        cout << ans << "\n";
    }
    return 0;
}
