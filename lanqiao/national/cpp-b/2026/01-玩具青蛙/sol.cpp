// 蓝桥杯 2026 国赛 C/C++ B 组 · A · 玩具青蛙（结果填空题）
// 组别：C/C++ B 组
// 洛谷 P16793  https://www.luogu.com.cn/problem/P16793
// 题意：S = Σ_{i=1}^{2026} 1/((2i-1)(2i+1))，化为最简分数 x/y，求 x+y。
// 做法：裂项 1/((2i-1)(2i+1)) = 1/2·(1/(2i-1) - 1/(2i+1))，
//       累加后中间项抵消，S = 1/2·(1 - 1/4053) = 2026/4053，gcd(2026,4053)=1。
// 答案：x=2026，y=4053，x+y = 6079。
#include <bits/stdc++.h>
using namespace std;

int main() {
    const long long N = 2026;
    long long num = N;          // 裂项化简后的分子
    long long den = 2 * N + 1;  // 分母 4053
    long long g = gcd(num, den);
    num /= g;
    den /= g;
    cout << num + den << '\n';  // 6079
    return 0;
}
