// 蓝桥杯 2025 省赛 第二场 C/C++ B 组 · B · 脉冲强度之和
//
// 题意：求所有满足 (1) p = k+(k+1)+...+(k+9)（k 为正整数）；(2) p 各位数字全都相同；
//       (3) 1 <= p <= 20255202 的 p 之和。
// 做法：直接 1..20255202 枚举 p，用「各位数字全相同」和「p = 10k+45 即 p%10==5 且 p>=55」
//       两个条件筛，累加即可（2*10^7 次判断，约 0.1 s）。
// 答案：6172830 = 55 + 555 + 5555 + 55555 + 555555 + 5555555。
// 复杂度：O(20255202 * 位数)，可忽略。
#include <bits/stdc++.h>
using namespace std;

const long long LIM = 20255202LL;

// 各位数字是否全部相同
bool sameDigits(long long x) {
    int d = x % 10;
    while (x) {
        if (x % 10 != d) return false;
        x /= 10;
    }
    return true;
}

int main() {
    long long sum = 0;
    for (long long p = 1; p <= LIM; ++p) {
        // 10 个连续正整数之和 = 10k + 45，k >= 1  <=>  p % 10 == 5 且 p >= 55
        if (p % 10 != 5 || p < 55) continue;
        if (sameDigits(p)) sum += p;
    }
    printf("%lld\n", sum);
    return 0;
}
