// 蓝桥杯 2022 国赛 C/C++ A 组 · A · 小蓝与钥匙
// 题意：28 个小朋友各持一把钥匙，恰有 14 人拿到自己的钥匙，其余 14 人都拿错，求方案数。
// 做法：先从 28 人中选出拿到自己钥匙的 14 人 C(28,14)；剩下 14 人构成错排 !14。
//       错排递推 !n=(n-1)(!(n-1)+!(n-2))，答案 = C(28,14)·!14，结果用 64 位无符号整数保存。
// 答案：1286583532342313400
#include <bits/stdc++.h>
using namespace std;

int main() {
    // 错排数 D[1..14]
    unsigned long long D[15];
    D[1] = 0;
    D[2] = 1;
    for (int i = 3; i <= 14; ++i)
        D[i] = (unsigned long long)(i - 1) * (D[i - 1] + D[i - 2]);

    // 组合数 C(28,14)
    unsigned long long C = 1;
    for (int i = 1; i <= 14; ++i)
        C = C * (28 - 14 + i) / i;

    unsigned long long ans = C * D[14];
    cout << ans << '\n';
    return 0;
}
