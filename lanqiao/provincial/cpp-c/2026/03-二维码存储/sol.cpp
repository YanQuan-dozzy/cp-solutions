// 蓝桥杯 2026 省赛 C/C++ C 组 · C · 二维码存储
//
// 题意：n×m 的 0/1 二维码，按行优先存储，每行补齐到 32 bit 的整数倍，
//       求总字节数。
// 做法：每行占 bits = ceil(m/32)*32 位，总共 n*bits 位，再除以 8。
// 复杂度：O(1)
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ll n, m;
    if (scanf("%lld %lld", &n, &m) != 2) return 0;
    ll rowBits = ((m + 31) / 32) * 32;
    printf("%lld\n", n * rowBits / 8);
    return 0;
}
