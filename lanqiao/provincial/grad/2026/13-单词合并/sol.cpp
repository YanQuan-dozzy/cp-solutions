// 蓝桥杯 2026 省赛 研究生组 · M · 单词合并
//
// 题意：n 个互不相同的单词（长度 <= 20）。统计有序对 (s_i, s_j)（i != j），使得对 s_i 恰好做
//       一次「插入一个小写字母」或「删除一个字母」能得到 s_j。
// 做法：一次操作改变长度 1，所以 s_i 比 s_j 多一个字母时 s_j 必是 s_i 删掉某个字母的结果。
//       对每个单词枚举所有「删一个字母」的结果（同一单词内部去重），在哈希表里查是否存在，
//       累计得到的数量即为「删除方向」的有序对数；插入方向与之对称，共 2 倍。
// 复杂度：O(n * L^2)
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<string> w(n);
    unordered_set<string> dict;
    dict.reserve(n * 2);
    char buf[64];
    for (int i = 0; i < n; ++i) {
        scanf("%s", buf);
        w[i] = buf;
        dict.insert(w[i]);
    }
    long long pairs = 0;
    for (auto& s : w) {
        vector<string> cand;
        cand.reserve(s.size());
        for (size_t i = 0; i < s.size(); ++i) {
            string t = s.substr(0, i) + s.substr(i + 1);
            cand.push_back(t);
        }
        sort(cand.begin(), cand.end());
        cand.erase(unique(cand.begin(), cand.end()), cand.end());
        for (auto& t : cand)
            if (dict.count(t)) ++pairs;      // (s, t)：删掉一个字母
    }
    printf("%lld\n", pairs * 2);             // 插入方向对称
    return 0;
}
