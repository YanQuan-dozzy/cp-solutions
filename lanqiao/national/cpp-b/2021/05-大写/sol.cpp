// 蓝桥杯 2021 国赛 C/C++ B 组 · E · 大写
// 题意：读入一个仅含大小写字母的字符串，把所有小写字母转成大写后输出。
// 做法：逐字符 toupper（或小写减 32）后原样输出；长度 ≤ 100，O(n)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    getline(cin, s);
    for (char &c : s) c = toupper((unsigned char)c);
    cout << s << "\n";
    return 0;
}
