// 蓝桥杯 2025 省赛 第二场 C/C++ B 组 · G · 破解信息
//
// 题意：求字符串 S 的字典序最大的回文子序列。
// 做法：设 c 为 S 中最大的字符、出现 cnt 次，则答案是 cnt 个 c（c^cnt）。
//       理由：① c^cnt 本身是回文（取所有 c 即可），以 c 开头；
//             ② 任何回文子序列首字符 <= c，首字符小于 c 的都更小；
//             ③ 首字符是 c 的回文 p，若前面 c 的个数 j < cnt，则 c^cnt 在第 j 位也是 c 而 p 不是
//                （或 p 已结束），c^cnt 更大；若 j == cnt，则 p 以 c^cnt 为前缀，回文性质迫使末尾
//                 cnt 个字符也是 c，于是 p 里 c 的个数 >= 2cnt，矛盾——除非 p 就是 c^cnt。
//       所以 c^cnt 就是字典序最大回文子序列。
// 复杂度：O(|S|)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    if (!(cin >> s)) return 0;
    char mx = 0;
    int cnt = 0;
    for (char c : s) {
        if (c > mx) {
            mx = c;
            cnt = 1;
        } else if (c == mx) {
            ++cnt;
        }
    }
    cout << string(cnt, mx) << '\n';
    return 0;
}
