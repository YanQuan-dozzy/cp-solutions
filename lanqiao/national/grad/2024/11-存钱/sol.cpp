// 蓝桥杯 2024 国赛 研究生组 · K · 存钱
// 余额以「分」为单位用整数维护，避免浮点误差；每天先按 0.005% 计息
// （利息不足 1 分的部分截断），再加入当天净存取额。复杂度 O(M)。
#include <bits/stdc++.h>
using namespace std;

// 把 "10000.00" / "-10000.01" / "300.01" 解析为分数（可负）
long long parseCents(const string &s) {
    int sign = 1;
    size_t i = 0;
    if (s[0] == '-') { sign = -1; i = 1; }
    else if (s[0] == '+') { i = 1; }

    long long yuan = 0, fen = 0;
    string::size_type dot = s.find('.', i);
    string intPart = (dot == string::npos) ? s.substr(i) : s.substr(i, dot - i);
    for (char c : intPart) yuan = yuan * 10 + (c - '0');

    if (dot != string::npos) {
        string frac = s.substr(dot + 1);
        while (frac.size() < 2) frac.push_back('0');
        fen = (frac[0] - '0') * 10 + (frac[1] - '0');
    }
    return sign * (yuan * 100 + fen);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int M;
    cin >> M;

    long long bal = 0;  // 单位：分
    for (int day = 0; day < M; ++day) {
        string s;
        cin >> s;

        // 0.005% = 5e-5；利息（分）= 余额(分) × 5 / 100000，向下取整
        long long interest = bal * 5 / 100000;
        bal += interest;
        bal += parseCents(s);

        // 保留两位小数输出
        long long yuan = bal / 100;
        long long fen = ((bal % 100) + 100) % 100;
        cout << yuan << "." << setfill('0') << setw(2) << fen << "\n";
    }
    return 0;
}
