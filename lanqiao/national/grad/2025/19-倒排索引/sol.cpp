// 蓝桥杯 2025 国赛 研究生组 · S · 倒排索引
// 题意：按 [min,max] 长度滑动窗口给文档建 N-Gram 索引；查询词与文档共享任一 gram 即匹配，统计匹配文档数。
// 做法：逐文档生成 gram 集合；查询词同样生成 gram 集合；逐个文档判断交集是否非空。
// 复杂度：n<=1000，串长<=20，直接集合运算即可。
#include <bits/stdc++.h>
using namespace std;

// 生成字符串 s 的 N-Gram 集合
unordered_set<string> grams(const string& s, int minl, int maxl) {
    unordered_set<string> res;
    if ((int)s.size() < minl) { res.insert(s); return res; }
    for (int len = minl; len <= maxl && len <= (int)s.size(); ++len) {
        for (int i = 0; i + len <= (int)s.size(); ++i)
            res.insert(s.substr(i, len));
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, minl, maxl;
    cin >> n >> minl >> maxl;
    vector<unordered_set<string>> docs(n);
    for (int i = 0; i < n; ++i) {
        string s;
        cin >> s;
        docs[i] = grams(s, minl, maxl);
    }
    string q;
    cin >> q;
    auto p = grams(q, minl, maxl);

    int ans = 0;
    for (const auto& d : docs) {
        bool hit = false;
        for (const string& g : p) {
            if (d.count(g)) { hit = true; break; }
        }
        if (hit) ++ans;
    }
    cout << ans << "\n";
    return 0;
}
