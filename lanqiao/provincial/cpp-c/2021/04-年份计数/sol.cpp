#include <bits/stdc++.h>
using namespace std;

// 年份计数：1000~9999 中，千位 == 十位，且个位 = 百位 + 1
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int cnt = 0;
    for (int y = 1000; y <= 9999; ++y) {
        int qian = y / 1000, bai = y / 100 % 10, shi = y / 10 % 10, ge = y % 10;
        if (qian == shi && ge == bai + 1) ++cnt;
    }
    cout << cnt << '\n';
    return 0;
}
