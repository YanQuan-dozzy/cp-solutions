// 蓝桥杯 2025 国赛 研究生组 · A · 最大周长（结果填空）
// 题意：长方形面积为 2025，长和宽均为正整数，求可能的最大周长。
// 做法：枚举面积的因数对 (a, b)，周长 = 2*(a+b)，取最大值。
// 答案：4052（取 a=1, b=2025）。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const long long area = 2025;
    long long best = 0;
    for (long long a = 1; a * a <= area; ++a) {
        if (area % a == 0) {
            long long b = area / a;
            best = max(best, 2 * (a + b));
        }
    }
    cout << best << "\n";
    return 0;
}
