// 蓝桥杯 2025 省赛 第二场 C/C++ A 组 · A · 消消乐
// 题意：只含 A/B 的串，每次可消掉一对 i<j 且 S[i]='A'、S[j]='B'，消到不能消时剩余字符数最大是多少。
// 做法：终态一定是 B*A*（保留的 B 全在保留的 A 之前）。设串里共有 B 个 'B'，可以证明
//       可行的分界点只能取 k = B：此时保留前 k 个位置的 B 与后 n-k 个位置的 A，
//       被消掉的 A、B 各为「前 k 个位置里 A 的个数」，两者相等，且每个 A 都在每个 B 左边，能配成对。
// 复杂度 O(n)，n ≤ 1e6。
#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    if (!(cin >> s)) return 0;
    int n = (int)s.size();
    int totB = (int)count(s.begin(), s.end(), 'B');   // 分界点 k = B 的个数
    int del = 0;                                      // 前 k 个位置里的 'A'，即要消掉的 A、B 各多少个
    for (int i = 0; i < totB; ++i)
        if (s[i] == 'A') ++del;
    cout << n - 2 * del << "\n";
    return 0;
}
