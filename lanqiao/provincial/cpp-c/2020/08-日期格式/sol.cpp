#include <bits/stdc++.h>
using namespace std;

// 日期格式：数字形式 "M D" -> 英文形式 "MonDD"（三字母缩写 + 两位日期）
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const char *mon[13] = {"", "Jan", "Feb", "Mar", "Apr", "May", "Jun",
                           "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
    int m, d;
    cin >> m >> d;
    cout << mon[m] << setw(2) << setfill('0') << d << '\n';
    return 0;
}
