// 蓝桥杯 2024 国赛 研究生组 · U · 分割字符串
// 合法分割：每段长度 ≤5，相邻两段字母集合互不相交。
// 求长度 ≤5 的本质不同子串中，从未在任何一条完整合法分割里作为一段出现的串，字典序输出。
//
// 状态用 26 位字母集合掩码：
//   f[i][len]：前缀 S[0,i) 能合法分割，且最后一段是 S[i-len,i)；
//   b[j][len]：后缀 S[j,n) 能合法分割，且第一段是 S[j,j+len)。
// 一段 S[i,j) 能出现在某条合法分割中 ⟺ 前向在 i 处存在与其掩码不交的末段、
//   后向在 j 处存在与其掩码不交的首段（i=0 / j=n 时该侧无约束）。
// 每位置仅 5 种段长，转移 5×5，复杂度 O(25n)，空间 O(5n)。
#include <bits/stdc++.h>
using namespace std;

static constexpr int MAXL = 5;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    int n = (int)s.size();

    // maskEnd[i][len]：S[i-len,i) 的字母集合；maskStart[j][len]：S[j,j+len) 的字母集合
    vector<array<int, MAXL + 1>> maskEnd(n + 1), maskStart(n + 1);
    for (int i = 1; i <= n; ++i) {
        int m = 0;
        for (int len = 1; len <= MAXL && len <= i; ++len) {
            m |= 1 << (s[i - len] - 'a');
            maskEnd[i][len] = m;
        }
    }
    for (int j = 0; j < n; ++j) {
        int m = 0;
        for (int len = 1; len <= MAXL && j + len <= n; ++len) {
            m |= 1 << (s[j + len - 1] - 'a');
            maskStart[j][len] = m;
        }
    }

    vector<array<bool, MAXL + 1>> f(n + 1), b(n + 1);
    for (int i = 1; i <= n; ++i)
        for (int len = 1; len <= MAXL && len <= i; ++len) {
            if (i == len) { f[i][len] = true; continue; }
            for (int l2 = 1; l2 <= MAXL && l2 <= i - len; ++l2)
                if (f[i - len][l2] &&
                    (maskEnd[i - len][l2] & maskEnd[i][len]) == 0) {
                    f[i][len] = true;
                    break;
                }
        }

    for (int j = n - 1; j >= 0; --j)
        for (int len = 1; len <= MAXL && j + len <= n; ++len) {
            if (j + len == n) { b[j][len] = true; continue; }
            for (int l2 = 1; l2 <= MAXL && j + len + l2 <= n; ++l2)
                if (b[j + len][l2] &&
                    (maskStart[j][len] & maskStart[j + len][l2]) == 0) {
                    b[j][len] = true;
                    break;
                }
        }

    unordered_set<string> used;
    set<string> ans;  // 直接按字典序收集答案
    for (int i = 0; i < n; ++i)
        for (int len = 1; len <= MAXL && i + len <= n; ++len) {
            int j = i + len;
            int piece = maskStart[i][len];
            string sub = s.substr(i, len);
            ans.insert(sub);

            bool leftOk = (i == 0);
            if (!leftOk)
                for (int l1 = 1; l1 <= MAXL && l1 <= i; ++l1)
                    if (f[i][l1] && (maskEnd[i][l1] & piece) == 0) {
                        leftOk = true;
                        break;
                    }
            if (!leftOk) continue;

            bool rightOk = (j == n);
            if (!rightOk)
                for (int l2 = 1; l2 <= MAXL && j + l2 <= n; ++l2)
                    if (b[j][l2] && (piece & maskStart[j][l2]) == 0) {
                        rightOk = true;
                        break;
                    }
            if (rightOk) used.insert(sub);
        }

    vector<string> rest;
    for (const string &t : ans)
        if (!used.count(t)) rest.push_back(t);

    cout << rest.size() << "\n";
    for (const string &t : rest) cout << t << "\n";
    return 0;
}
