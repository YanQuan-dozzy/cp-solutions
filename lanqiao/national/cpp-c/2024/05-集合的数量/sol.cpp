// 蓝桥杯 2024 国赛 C/C++ C 组 · E · 集合的数量
// 洛谷 P12314  https://www.luogu.com.cn/problem/P12314
// 题意：每行是一个未去重的集合串（如 {"a","b","b"}），集合内去重、集合间再去重，求本质不同集合数。
// 做法：解析字符串元素，排序去重后拼成规范键，插入全局集合，最后取集合大小。
// 复杂度 O(n·|S_i|·log)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    set<string> seen;

    for (int i = 0; i < n; ++i) {
        string line;
        cin >> line;
        line = line.substr(1, line.size() - 2);  // 去掉两端 { }
        stringstream ss(line);
        string token;
        set<string> elems;
        while (getline(ss, token, ',')) {
            if (token.front() == '"') token = token.substr(1);
            if (token.back() == '"') token.pop_back();
            elems.insert(token);
        }
        string key;
        for (const string &e : elems) {
            if (!key.empty()) key += "|";
            key += e;
        }
        seen.insert(key);
    }

    cout << seen.size() << "\n";
    return 0;
}
