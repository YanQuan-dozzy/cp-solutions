// 生日相遇问题（21231）
// 从 2025 年开始往后 k 年，问哪些年份里「m 月 d1 日」和「n 月 d2 日」落在同一个星期几。
// 做法：把日期换算成「距 2025-01-01 的天数」，两个日期相差 7 的整数倍即同一天星期。
// 2 月 29 日在平年按 28 日算（题目口径）。
// 复杂度：O(k * 12)
#include <bits/stdc++.h>
using namespace std;

static bool isLeap(int y) {
    return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0;
}

static int daysInMonth(int y, int m) {
    static const int d[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    return (m == 2 && isLeap(y)) ? 29 : d[m - 1];
}

// (y, m, d) 距 2025-01-01 的天数，d 已按平年规则修正过
static long long dayOffset(int y, int m, int d) {
    long long days = 0;
    for (int yy = 2025; yy < y; ++yy) days += isLeap(yy) ? 366 : 365;
    for (int mm = 1; mm < m; ++mm) days += daysInMonth(y, mm);
    return days + d - 1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m, d1, n, d2, k;
    cin >> m >> d1 >> n >> d2 >> k;

    bool found = false;
    for (int y = 2025; y < 2025 + k; ++y) {
        int a = (m == 2 && d1 == 29 && !isLeap(y)) ? 28 : d1;
        int b = (n == 2 && d2 == 29 && !isLeap(y)) ? 28 : d2;
        if (dayOffset(y, m, a) % 7 == dayOffset(y, n, b) % 7) {
            cout << y << '\n';
            found = true;
        }
    }
    if (!found) cout << "No Answer\n";
    return 0;
}
