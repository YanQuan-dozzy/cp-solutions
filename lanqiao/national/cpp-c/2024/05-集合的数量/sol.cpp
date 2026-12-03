// 蓝桥杯 2024 国赛 C/C++ C 组 · E · 集合的数量（题号 20127，洛谷 P12314）
// 题意：每行是一个未去重的集合串（如 {"a","b","b"}），集合内去重、集合间再去重，
//       求本质不同的集合数量。
// 做法：去掉外层花括号，按逗号切分元素并剥去两端引号；集合内排序去重后，
//       重新拼成规范表示（元素仍带引号）作为 key，插入全局 set，最后取 set 大小。
// 边界：空集 {} 与含空串的集合 {""} 必须区分——规范表示分别为 "{}" 与 "{\"\"}"。
// 复杂度：O(n · s · log s)，s ≤ 5；空间 O(n · s)。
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

        // 去掉两端花括号；line 形如 {"a","b"} 或 {}
        string body = line.substr(1, line.size() - 2);

        set<string> elems;  // set 同时完成集合内去重与排序
        stringstream ss(body);
        string token;
        while (getline(ss, token, ',')) {
            // token 形如 "abc" 或 ""；剥去两端引号
            if (token.size() >= 2 && token.front() == '"' && token.back() == '"')
                token = token.substr(1, token.size() - 2);
            elems.insert(token);
        }

        // 重新拼成规范表示：空集为 {}，含空串的集合为 {""}，二者不会混淆
        string key = "{";
        bool first = true;
        for (const string &e : elems) {
            if (!first) key += ",";
            key += '"' + e + '"';
            first = false;
        }
        key += "}";
        seen.insert(key);
    }

    cout << seen.size() << "\n";
    return 0;
}
