// 蓝桥杯 2020 国赛 C/C++ C 组 · A · 美丽的 2
// 做法：枚举公元 1 年到 2020 年，逐位判断数位中是否含数字 2，累加计数。
// 复杂度：O(2020 · 4)；答案：563。
#include <bits/stdc++.h>
using namespace std;

// 判断十进制数位中是否出现数字 2
bool hasTwo(int x) {
    while (x) {
        if (x % 10 == 2) return true;
        x /= 10;
    }
    return false;
}

int main() {
    int ans = 0;
    for (int year = 1; year <= 2020; ++year)
        if (hasTwo(year)) ++ans;
    cout << ans << "\n";
    return 0;
}
