// 蓝桥杯 2022 省赛 C/C++ B 组 · B · 顺子日期
//
// 题意：2022 年的日期写成 yyyymmdd 八位数，问有多少个日期中某连续三位是「顺子」（如 123，只算递增）。
// 做法：枚举 2022 年每一天拼成 8 位数，检查每个长度为 3 的窗口是否满足 d[i+1]=d[i]+1 且 d[i+2]=d[i]+2。
// 复杂度：O(365 * 8)。
// 答案：14（01-20~01-29 共 10 个，10-12、11-23、12-30、12-31 各 1 个）
#include <bits/stdc++.h>
using namespace std;

int main() {
    const int mdays[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int cnt = 0;
    for (int m = 1; m <= 12; ++m) {
        for (int d = 1; d <= mdays[m]; ++d) {
            long long v = 20220000 + m * 100 + d;  // 2022 年的 yyyymmdd
            int dig[8];
            for (int i = 7; i >= 0; --i) {
                dig[i] = v % 10;
                v /= 10;
            }
            bool ok = false;
            for (int i = 0; i + 2 < 8; ++i)
                if (dig[i + 1] == dig[i] + 1 && dig[i + 2] == dig[i] + 2) {
                    ok = true;
                    break;
                }
            if (ok) ++cnt;
        }
    }
    cout << cnt << '\n';  // 14
    return 0;
}
