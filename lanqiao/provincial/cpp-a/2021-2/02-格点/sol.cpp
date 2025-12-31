// 蓝桥杯 2021 省赛第二场 C/C++ A 组 · B · 格点
//
// 题意：统计第一象限格点 (x,y)（x>0, y>0）中满足 x·y ≤ 2021 的点数。
// 做法：固定 x = 1..2021，此时合法的 y 恰有 ⌊2021/x⌋ 个，全部累加即可。
//       等价的对称双曲线法：2·Σ_{x≤⌊√n⌋}⌊n/x⌋ − ⌊√n⌋²，两者都得 15698。
// 复杂度：O(n)，n = 2021。
// 答案：15698
#include <bits/stdc++.h>
using namespace std;

int main() {
    const int n = 2021;
    long long cnt = 0;
    for (int x = 1; x <= n; ++x) cnt += n / x;
    printf("%lld\n", cnt);
    return 0;
}
