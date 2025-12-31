// 蓝桥杯 2024 国赛 研究生组 · U · 分割字符串
// 求长度 ≤5 的本质不同子串中，从未在任何合法分割里作为一段出现过的串，字典序输出。
// 合法分割：每段长度 ≤5，相邻两段字母集合互不相交。
// 本实现为暴力 DFS 枚举全部分割方案：某段只要在一条能走通的完整分割中出现，就标记为已使用；
// 最后收集所有未被使用的长度 ≤5 子串并排序。仅适合 |S|≤10 的 30% 数据。
#include <bits/stdc++.h>
using namespace std;

string s;
int n;
unordered_set<string> used;

static int maskOf(const string &t) {
    int m = 0;
    for (char c : t) m |= 1 << (c - 'a');
    return m;
}

bool dfs(int pos, int prevMask) {
    if (pos == n) return true;
    bool ok = false;
    for (int len = 1; len <= 5 && pos + len <= n; ++len) {
        string seg = s.substr(pos, len);
        int m = maskOf(seg);
        if (m & prevMask) continue;  // 与上一段有公共字母，不合法
        if (dfs(pos + len, m)) {
            used.insert(seg);
            ok = true;
        }
    }
    return ok;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> s;
    n = (int)s.size();

    dfs(0, 0);

    set<string> ans;
    for (int l = 0; l < n; ++l)
        for (int len = 1; len <= 5 && l + len <= n; ++len) {
            string sub = s.substr(l, len);
            if (!used.count(sub)) ans.insert(sub);
        }

    cout << ans.size() << "\n";
    for (const string &t : ans) cout << t << "\n";
    return 0;
}
