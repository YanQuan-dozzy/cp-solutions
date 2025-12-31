// 蓝桥杯 2024 国赛 C/C++ C 组 · C · 存钱
// 洛谷 P12313  https://www.luogu.com.cn/problem/P12313
// 题意：每日按余额 0.005% 计息（不足 1 分忽略），再计入当日净存取，输出每日末余额（两位小数）。
// 做法：全部用「分」为单位的整数运算，避免浮点误差。当日利息 = floor(上日末余额 × 5 / 100000)。
// 复杂度 O(M)，M ≤ 2×10^5。
#include <bits/stdc++.h>
using namespace std;

// 把小数字符串（最多两位小数）换算成分
long long toCents(const string &s) {
    int sign = 1;
    size_t i = 0;
    if (s[0] == '-') { sign = -1; i = 1; }
    long long yuan = 0;
    int cents = 0;
    size_t dot = s.find('.', i);
    if (dot == string::npos) {
        yuan = stoll(s.substr(i));
    } else {
        yuan = stoll(s.substr(i, dot - i));
        string c = s.substr(dot + 1);
        while (c.size() < 2) c += '0';
        cents = stoi(c.substr(0, 2));
    }
    return sign * (yuan * 100 + cents);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int M;
    cin >> M;
    long long balance = 0;  // 单位：分
    for (int i = 0; i < M; ++i) {
        string s;
        cin >> s;
        long long interest = balance * 5 / 100000;  // 向下取整，不足 1 分忽略
        balance += interest + toCents(s);
        cout << balance / 100 << "." << setw(2) << setfill('0') << balance % 100 << "\n";
    }
    return 0;
}
