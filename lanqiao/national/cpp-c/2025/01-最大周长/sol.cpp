// 蓝桥杯 2025 国赛 C/C++ C 组 · A · 最大周长（结果填空）
// 题意：面积为 2025 的整数边长矩形，求最大周长。
// 做法：枚举所有整数边长因子 w，周长 = 2(w + 2025/w)，取最大值。
// 答案：4052。
#include <bits/stdc++.h>
using namespace std;

int main() {
    const long long S = 2025;
    long long ans = 0;
    for (long long w = 1; w <= S; ++w) {
        if (S % w == 0) {
            ans = max(ans, 2 * (w + S / w));
        }
    }
    cout << ans << "\n";
    return 0;
}
