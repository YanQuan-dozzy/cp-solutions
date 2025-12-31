// 蓝桥杯 2024 省赛 C/C++ B 组 · D · R 格式
//
// 题意：给定 1 ≤ n ≤ 1000 和浮点数 d（字符串长度 ≤ 1024），输出 round(d * 2^n) 的整数形式。
// 做法：定点大整数。把 d 去掉小数点存成整数字符串 S（小数点后有 k 位），
//       则 d = S / 10^k，答案 = round(S * 2^n / 10^k)。用十进制数组把 S 连乘 2 共 n 次，
//       此时最低 k 位就是小数部分：小数首位 ≥ 5 即进位，其余位截掉即为答案。
// 复杂度：O(n · len)，len ≤ 1024 + 302，约 1.3×10^6 次操作。
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    string d;
    if (!(cin >> n >> d)) return 0;

    string s;
    int k = 0;                     // 小数点后的位数
    bool dot = false;
    for (char ch : d) {
        if (ch == '.') { dot = true; continue; }
        s.push_back(ch);
        if (dot) k++;
    }
    int p = 0;                                  // 去前导零（至少留一位）
    while (p + 1 < (int)s.size() && s[p] == '0') p++;
    s = s.substr(p);

    vector<int> v;                              // 低位在前
    for (int i = (int)s.size() - 1; i >= 0; i--) v.push_back(s[i] - '0');

    for (int it = 0; it < n; it++) {            // 连乘 2 共 n 次
        int carry = 0;
        for (int &x : v) {
            int t = x * 2 + carry;
            x = t % 10;
            carry = t / 10;
        }
        if (carry) v.push_back(carry);
    }
    while ((int)v.size() < k + 1) v.push_back(0);   // 保证有整数位可比

    bool up = (k > 0 && v[k - 1] >= 5);         // 小数首位，四舍五入
    if (up) {                                   // 整数部分加一
        int i = k, carry = 1;
        while (carry && i < (int)v.size()) {
            int t = v[i] + carry;
            v[i] = t % 10;
            carry = t / 10;
            i++;
        }
        if (carry) v.push_back(1);
    }

    int hi = (int)v.size() - 1;                 // 输出 v[k..] 表示的数
    while (hi >= k && v[hi] == 0) hi--;
    if (hi < k) putchar('0');
    else for (int i = hi; i >= k; i--) putchar('0' + v[i]);
    putchar('\n');
    return 0;
}
