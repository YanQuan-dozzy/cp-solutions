// 蓝桥杯 2024 国赛 C/C++ C 组 · D · 进制判断
// 题意：给定字符串 A_i 与十进制上界 B_i，分别尝试 2/4/8/16 进制解释，
//       若合法且值 ≤ B_i 的解释唯一，输出该值；否则输出 -1。
// 做法：枚举四种进制，先校验数位合法性，再计算数值（超界即截断），用集合去重判唯一性。
// 复杂度 O(n·4·|A_i|)。
#include <bits/stdc++.h>
using namespace std;

int digitValue(char c) {
    if (isdigit(c)) return c - '0';
    return c - 'A' + 10;
}

bool validDigit(const string &s, int base) {
    for (char c : s) {
        if (digitValue(c) >= base) return false;
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    int bases[4] = {2, 4, 8, 16};

    while (n--) {
        string s;
        long long B;
        cin >> s >> B;

        set<long long> good;
        for (int base : bases) {
            if (!validDigit(s, base)) continue;
            long long val = 0;
            bool overflow = false;
            for (char c : s) {
                val = val * base + digitValue(c);
                if (val > B) { overflow = true; break; }
            }
            if (!overflow) good.insert(val);
        }

        if (good.size() == 1) cout << *good.begin() << "\n";
        else cout << -1 << "\n";
    }
    return 0;
}
