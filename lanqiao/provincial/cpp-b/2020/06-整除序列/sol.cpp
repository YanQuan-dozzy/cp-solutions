// 蓝桥杯 2020 省赛 B 组（第一场）F · 整除序列
//
// 题意：序列首项为 n，之后每项是前一项整除 2，输出所有值为正数的项。
// 做法：直接 while 循环，n /= 2 直到 0。n <= 1e18，最多输出 60 项。
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n;
    if (scanf("%lld", &n) != 1) return 0;
    bool first = true;
    while (n > 0) {
        if (!first) putchar(' ');
        printf("%lld", n);
        first = false;
        n /= 2;
    }
    putchar('\n');
    return 0;
}
