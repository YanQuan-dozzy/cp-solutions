// 蓝桥杯 2023 省赛 C/C++ A 组 · H · 异或和之和
// 题意：给定 n <= 1e5 的数组（0 <= A_i <= 2^20），求所有子段异或和之和。
// 做法：设前缀异或 P[0]=0, P[i]=A_1^...^A_i，则子段 [L,R] 的异或和为 P[R]^P[L-1]。
//       按位独立统计：第 b 位上，若 n+1 个前缀异或中有 c0 个 0、c1 个 1，
//       那么这一位对总和的贡献是 2^b * c0 * c1（一 0 一 1 配对，异或后该位为 1）。
// 复杂度：O(n · 21)，21 位覆盖 A_i <= 2^20。注意答案量级需 long long。
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    int cnt[21][2] = {0};
    int px = 0;
    for (int b = 0; b <= 20; ++b) cnt[b][0] = 1;  // 前缀 P[0] = 0，每一位都是 0
    for (int i = 0; i < n; ++i) {
        int x;
        scanf("%d", &x);
        px ^= x;
        for (int b = 0; b <= 20; ++b) ++cnt[b][(px >> b) & 1];
    }
    long long ans = 0;
    for (int b = 0; b <= 20; ++b) ans += (1LL << b) * cnt[b][0] * cnt[b][1];
    printf("%lld\n", ans);
    return 0;
}
