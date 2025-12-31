// 蓝桥杯 2021 省赛 第二场 C/C++ B 组 · C · 格点
//
// 题意：统计正整数对 (x, y) 的数量，满足 x * y <= 2021。
// 做法：固定 x，则 y 可取 1..floor(2021/x)，对 x = 1..2021 求和；O(sqrt) 也可，O(n) 已足够。
// 答案：15698
#include <bits/stdc++.h>
using namespace std;

int main() {
    const int N = 2021;
    long long ans = 0;
    for (int x = 1; x <= N; ++x) ans += N / x;
    printf("%lld\n", ans);
    return 0;
}
