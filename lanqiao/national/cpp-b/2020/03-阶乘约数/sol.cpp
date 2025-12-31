// 蓝桥杯 2020 国赛 C/C++ B 组 · C · 阶乘约数
// 做法：统计 2..100 每个质数在 100! 中的指数 e_p；由唯一分解，
//       正约数个数 = ∏(e_p + 1)。结果用 long long。
// 复杂度：O(100 · √100)；答案：39001250856960000。
#include <bits/stdc++.h>
using namespace std;

int main() {
    vector<int> exp(101, 0);
    for (int i = 2; i <= 100; ++i) {
        int x = i;
        for (int p = 2; p * p <= x; ++p) {
            while (x % p == 0) {
                ++exp[p];
                x /= p;
            }
        }
        if (x > 1) ++exp[x];
    }

    long long ans = 1;
    for (int p = 2; p <= 100; ++p) ans *= (exp[p] + 1);
    cout << ans << "\n";
    return 0;
}
