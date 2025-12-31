// 蓝桥杯 2021 省赛 C/C++ A 组 · G · 异或数列
// 题意：n 个数轮流分配给 a 或 b（Alice 先手），每人每步挑一个未被用的数，异或到任一方的数上，
//       最后比较 a、b 大小，双方最优策略下判断胜负（1 Alice 胜 / 0 平 / -1 Alice 败）。
// 做法：最终 a xor b = S（全部数的异或和）。S = 0 必平局；否则比较大小等价于比较 S 的最高位 k：
//       谁手里「第 k 位为 1 的数」有奇数个，谁的数就更大。设 cnt 为第 k 位为 1 的个数（必为奇数）：
//       cnt = 1 时先手直接把这个数拿给自己即可胜；cnt >= 3 时无人能抢占决定性的一次，
//       胜负由总步数 n 的奇偶决定 —— 轮到最后一步的人可以把最后一个关键数留给自己，n 为奇数先手胜，
//       否则后手胜。
// 复杂度：O(sum n * 64)，答案按 1 / 0 / -1 输出。
#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n;
        scanf("%d", &n);
        unsigned long long s = 0;
        int bitCnt[64] = {0};
        for (int i = 0; i < n; ++i) {
            unsigned long long x;
            scanf("%llu", &x);
            s ^= x;
            while (x) {
                bitCnt[__builtin_ctzll(x)]++;
                x &= x - 1;
            }
        }
        if (s == 0) {
            puts("0");
        } else {
            int k = 63 - __builtin_clzll(s);   // S 的最高位，该位上 1 的个数为奇数
            if (bitCnt[k] == 1 || (n & 1))
                puts("1");
            else
                puts("-1");
        }
    }
    return 0;
}
