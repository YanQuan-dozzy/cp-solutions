// 蓝桥杯 2020 省赛 B 组（第一场）G · 解码
//
// 题意：简写规则是「字母 + 出现次数」，如 H3el5o2 还原成 HHHellllloo。
//   没有跟数字的字母只出现一次。题目保证不会把超过 9 个连续相同字符简写。
// 做法：一次扫描。遇到字母先输出一个；若紧跟数字 d，再补输出 d-1 个。
#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    if (!(cin >> s)) return 0;
    string out;
    for (size_t i = 0; i < s.size(); ++i) {
        if (isalpha((unsigned char)s[i])) {
            out.push_back(s[i]);
            if (i + 1 < s.size() && isdigit((unsigned char)s[i + 1])) {
                int d = s[i + 1] - '0';
                out.append(d - 1, s[i]);
                ++i;                       // 跳过这个数字
            }
        }
    }
    printf("%s\n", out.c_str());
    return 0;
}
