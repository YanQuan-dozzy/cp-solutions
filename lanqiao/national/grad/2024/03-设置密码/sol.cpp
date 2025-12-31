// 蓝桥杯 2024 国赛 研究生组 · C · 设置密码
// 统计大写/小写/数字/特殊字符四类出现情况与特殊字符种类数，按长度与组合判定 0~3。
// 复杂度 O(T · |S|)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const string SPECIAL = "~!@#$%^&*()_";
    auto isSpecial = [&](char c) {
        return SPECIAL.find(c) != string::npos;
    };

    int T;
    cin >> T;
    while (T--) {
        string s;
        cin >> s;

        bool upper = false, lower = false, digit = false, spec = false;
        set<char> specKinds;
        bool legal = true;

        for (char c : s) {
            if (isupper(c)) upper = true;
            else if (islower(c)) lower = true;
            else if (isdigit(c)) digit = true;
            else if (isSpecial(c)) { spec = true; specKinds.insert(c); }
            else { legal = false; break; }  // 其它可打印字符：不合法
        }

        if (!legal) { cout << 0 << "\n"; continue; }

        int kinds = int(upper) + int(lower) + int(digit) + int(spec);
        int len = (int)s.size();

        bool strong = len >= 12 &&
                      (kinds == 4 || (kinds == 3 && spec && specKinds.size() >= 3));

        if (strong) {
            cout << 3 << "\n";
        } else if (len >= 8 && kinds >= 2) {
            cout << 2 << "\n";
        } else if (len >= 6) {
            cout << 1 << "\n";
        } else {
            cout << 0 << "\n";
        }
    }
    return 0;
}
