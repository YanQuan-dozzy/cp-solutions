// 蓝桥杯 2023 省赛 C/C++ A 组 · C · 平方差
// 题意：输入两个十进制整数 A、B（|A|,|B| <= 10^100），输出 A^2 - B^2。
// 做法：手写十进制大整数（符号 + 低位在前的数字向量），竖式乘方求 |A|^2、|B|^2，
//       再按绝对值大小做减法并确定符号；输出不带前导零，结果 0 输出 0。
// 复杂度：O(L^2)，L <= 101（乘方主导）。
#include <bits/stdc++.h>
using namespace std;

struct Big {
    int sign = 1;   // 符号，0 统一记为正
    vector<int> d;  // 低位在前，无多余前导零
};

static void trim(Big &a) {
    while (a.d.size() > 1 && a.d.back() == 0) a.d.pop_back();
    if (a.d.size() == 1 && a.d[0] == 0) a.sign = 1;
}

static Big parse(const string &s) {
    Big r;
    size_t i = 0;
    if (i < s.size() && (s[i] == '+' || s[i] == '-')) {
        if (s[i] == '-') r.sign = -1;
        ++i;
    }
    for (size_t k = s.size(); k > i; --k) {
        char c = s[k - 1];
        if (c >= '0' && c <= '9') r.d.push_back(c - '0');
    }
    if (r.d.empty()) r.d.push_back(0);
    trim(r);
    return r;
}

// 比较绝对值：|a| > |b| 返回 1，相等 0，|a| < |b| 返回 -1
static int cmpAbs(const Big &a, const Big &b) {
    if (a.d.size() != b.d.size()) return a.d.size() > b.d.size() ? 1 : -1;
    for (int i = (int)a.d.size() - 1; i >= 0; --i)
        if (a.d[i] != b.d[i]) return a.d[i] > b.d[i] ? 1 : -1;
    return 0;
}

static Big mulAbs(const Big &a, const Big &b) {  // 绝对值相乘
    Big c;
    c.d.assign(a.d.size() + b.d.size(), 0);
    for (size_t i = 0; i < a.d.size(); ++i)
        for (size_t j = 0; j < b.d.size(); ++j) c.d[i + j] += a.d[i] * b.d[j];
    int carry = 0;
    for (size_t i = 0; i < c.d.size(); ++i) {
        c.d[i] += carry;
        carry = c.d[i] / 10;
        c.d[i] %= 10;
    }
    while (carry > 0) { c.d.push_back(carry % 10); carry /= 10; }
    trim(c);
    return c;
}

static Big subAbs(const Big &a, const Big &b) {  // 要求 |a| >= |b|，返回 |a| - |b|
    Big c;
    c.d.assign(a.d.size(), 0);
    int borrow = 0;
    for (size_t i = 0; i < a.d.size(); ++i) {
        int cur = a.d[i] - borrow - (i < b.d.size() ? b.d[i] : 0);
        if (cur < 0) { cur += 10; borrow = 1; } else borrow = 0;
        c.d[i] = cur;
    }
    trim(c);
    return c;
}

static void print(const Big &a) {
    if (a.sign < 0) putchar('-');
    for (int i = (int)a.d.size() - 1; i >= 0; --i) putchar('0' + a.d[i]);
    putchar('\n');
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string sa, sb;
    if (!(cin >> sa)) return 0;
    cin >> sb;
    Big A = parse(sa), B = parse(sb);
    Big a2 = mulAbs(A, A), b2 = mulAbs(B, B);  // 平方后一定非负
    int c = cmpAbs(a2, b2);
    if (c == 0) { puts("0"); return 0; }
    Big r = (c > 0) ? subAbs(a2, b2) : subAbs(b2, a2);
    r.sign = (c > 0) ? 1 : -1;
    trim(r);
    print(r);
    return 0;
}
