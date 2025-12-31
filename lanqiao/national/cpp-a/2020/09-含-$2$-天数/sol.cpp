// 蓝桥杯 2020 国赛 C/C++ A 组 · I · 含 2 天数
// 做法：按年/月/日枚举 1900-01-01 至 9999-12-31 的每一天，判断年月日数位中是否含数字 2
// 复杂度：O(年份 × 366)，约 300 万天
// 答案：1994240
#include <bits/stdc++.h>
using namespace std;

bool has2(int x) {
    while (x > 0) {
        if (x % 10 == 2) return true;
        x /= 10;
    }
    return false;
}

bool leap(int y) {
    return y % 400 == 0 || (y % 4 == 0 && y % 100 != 0);
}

int main() {
    int dim[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    long long ans = 0;
    for (int y = 1900; y <= 9999; ++y) {
        dim[2] = leap(y) ? 29 : 28;
        for (int m = 1; m <= 12; ++m) {
            for (int d = 1; d <= dim[m]; ++d) {
                if (has2(y) || has2(m) || has2(d)) ++ans;
            }
        }
    }
    cout << ans << "\n";
    return 0;
}
