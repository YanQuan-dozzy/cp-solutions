// 蓝桥杯 2020 省赛 C/C++ A 组 · B · 既约分数
//
// 题意：统计有序对 (i, j)，1 <= i, j <= 2020，且 gcd(i, j) = 1 的个数。
// 做法：双重循环枚举全部 2020^2 对，用 std::gcd 判既约；答案 2481215。
// 复杂度 O(N^2 log N)，N = 2020，约 4e6 次 gcd，毫秒级。答案用 int 也放得下。
#include <bits/stdc++.h>
using namespace std;

int main() {
    int ans = 0;
    for (int i = 1; i <= 2020; ++i)
        for (int j = 1; j <= 2020; ++j)
            if (gcd(i, j) == 1) ++ans;
    printf("%d\n", ans);
    return 0;
}
