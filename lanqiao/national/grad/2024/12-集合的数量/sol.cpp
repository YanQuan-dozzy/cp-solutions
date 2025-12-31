// 蓝桥杯 2024 国赛 研究生组 · L · 集合的数量
// 每行形如 {"a","b","b"}；先集合内去重，排序后拼成串，再放入全局集合统计不同集合数。
// 复杂度 O(n · 5 · 4 log 5)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    cin.ignore();

    set<string> seen;

    for (int i = 0; i < n; ++i) {
        string line;
        getline(cin, line);

        set<string> elems;  // 集合内去重
        string cur;
        for (char c : line) {
            if (isalpha(c)) {
                cur.push_back(c);
            } else if (!cur.empty()) {
                elems.insert(cur);
                cur.clear();
            }
        }
        if (!cur.empty()) elems.insert(cur);

        // 排序后拼接，得到该集合的规范表示
        string key;
        for (const string &e : elems) key += e + ",";
        seen.insert(key);
    }

    cout << seen.size() << "\n";
    return 0;
}
