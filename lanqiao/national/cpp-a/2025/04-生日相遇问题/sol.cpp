// 蓝桥杯 2025 国赛 C/C++ A 组 · D · 生日相遇问题
// 思路：枚举 [2025, 2025+k] 每一年，分别计算两个生日在该年的星期几，相同则输出。
// 闰年：能被 4 整除但不能被 100 整除，或能被 400 整除；2 月 29 日在非闰年按 2 月 28 日算。
// 复杂度：O(k)，k ≤ 50。
#include <bits/stdc++.h>
using namespace std;

int m1, d1, m2, d2, k;

bool leap(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

// 每月天数（平年）
int dm[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

// 某年某月某日是该年的第几天；2 月 29 日遇非闰年按 2 月 28 日处理
int dayOfYear(int y, int m, int d) {
    if (m == 2 && d == 29 && !leap(y)) d = 28;
    int feb = leap(y) ? 29 : 28;
    int ans = 0;
    for (int i = 1; i < m; ++i) ans += (i == 2 ? feb : dm[i]);
    return ans + d;
}

// 2025 年以来累计天数
long long daysBefore(int y) {
    long long res = 0;
    for (int i = 2025; i < y; ++i) res += leap(i) ? 366 : 365;
    return res;
}

// 星期几：返回 0..6；2025-01-01 为星期三，用样例校准偏移
int weekday(int y, int m, int d) {
    long long total = daysBefore(y) + dayOfYear(y, m, d) - 1;
    return ((total % 7) + 3) % 7;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> m1 >> d1 >> m2 >> d2 >> k;
    bool any = false;
    for (int y = 2025; y <= 2025 + k; ++y) {
        if (weekday(y, m1, d1) == weekday(y, m2, d2)) {
            cout << y << '\n';
            any = true;
        }
    }
    if (!any) cout << "No Answer\n";
    return 0;
}
