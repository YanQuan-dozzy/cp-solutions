// 蓝桥杯 2026 国赛 C/C++ A 组 · C · 多项式积分
// 题意：读入一个按次数从高到低排列的整系数多项式，输出其不定积分（不写积分常数）。
// 做法：逐项解析 (系数 c, 次数 e)，积分后系数为 c/(e+1)，次数为 e+1；分数约分化简。
// 输出按题面规则省略系数 1、分母为 1 时输出整数、次数 1 输出 x。
// 复杂度：O(项数)，系数/次数均在 int64 范围内。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    getline(cin, s);

    struct Term { long long num, den; int exp; };
    vector<Term> ans;

    int n = (int)s.size();
    int i = 0;
    while (i < n) {
        int sign = 1;
        if (s[i] == '-') { sign = -1; ++i; }
        else if (s[i] == '+') { ++i; }

        int j = i;
        while (j < n && s[j] != '+' && s[j] != '-') ++j;
        string body = s.substr(i, j - i);
        i = j;

        long long c;
        int e;
        size_t xpos = body.find('x');
        if (xpos == string::npos) {
            c = stoll(body);
            e = 0;
        } else {
            string cs = body.substr(0, xpos);
            c = cs.empty() ? 1 : stoll(cs);
            size_t p = body.find('^', xpos);
            e = (p == string::npos) ? 1 : stoi(body.substr(p + 1));
        }
        c *= sign;

        long long den = e + 1LL;
        long long g = gcd(llabs(c), den);
        long long num = c / g;
        den /= g;
        ans.push_back({num, den, e + 1});
    }

    bool first = true;
    string out;
    for (auto &t : ans) {
        long long num = t.num, den = t.den;
        int e = t.exp;
        long long absNum = llabs(num);

        string coeff;
        if (den == 1) {
            if (absNum != 1) coeff = to_string(absNum);
        } else {
            coeff = to_string(absNum) + "/" + to_string(den);
        }
        string var = (e == 1) ? "x" : ("x^" + to_string(e));

        if (first) {
            if (num < 0) out.push_back('-');
        } else {
            out.push_back(num < 0 ? '-' : '+');
        }
        out += coeff;
        out += var;
        first = false;
    }

    cout << out << '\n';
    return 0;
}
