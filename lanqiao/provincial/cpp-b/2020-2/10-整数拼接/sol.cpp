// 蓝桥杯 2020 省赛 B 组（第一场）I · 整数拼接
//
// 题意：n 个数，任取两个不同下标 i、j（有序，(i,j) 与 (j,i) 算两种），
//   拼成 A_i 在前、A_j 在后的整数，问有多少种拼法使结果是 K 的倍数。
//
// 做法：设 A_j 有 L 位，则拼接结果 = A_i * 10^L + A_j。
//   要求 (A_i * 10^L + A_j) % K == 0，即 A_j % K == (-A_i * 10^L) % K。
//   于是按「位数 L + 余数」把数组里的数装桶：
//     cnt[L][r] = 位数为 L 且 mod K == r 的数的个数
//   对每个 A_i，枚举 L = 1..10，把 cnt[L][需要余数] 累加即可。
//
//   注意 i != j：把所有数都装进桶后，每个 A_i 查询的结果里可能包含它自己这一份，
//   当且仅当「L 等于 A_i 的位数」且「需要的余数恰好等于 A_i % K」时，要减掉 1。
//
// 复杂度 O(10 * n + 10 * K)，n、K <= 1e5。
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    long long K;
    if (scanf("%d %lld", &n, &K) != 2) return 0;

    vector<long long> a(n);
    for (int i = 0; i < n; ++i) scanf("%lld", &a[i]);

    // pow10[L] = 10^L mod K
    vector<long long> pw(11, 1 % K);
    for (int L = 1; L <= 10; ++L) pw[L] = pw[L - 1] * 10 % K;

    // cnt[L][r] = 位数为 L 且 mod K == r 的数的个数
    vector<vector<int>> cnt(11, vector<int>((size_t)K, 0));
    vector<int> lenOf(n);
    for (int i = 0; i < n; ++i) {
        lenOf[i] = (int)to_string(a[i]).size();
        ++cnt[lenOf[i]][(size_t)(a[i] % K)];
    }

    long long ans = 0;
    for (int i = 0; i < n; ++i) {
        for (int L = 1; L <= 10; ++L) {
            long long r = (K - a[i] % K * pw[L] % K) % K;    // A_j % K 应为 (-A_i * 10^L) mod K
            ans += cnt[L][(size_t)r];
        }
        // 扣掉「自己拼自己」这一个非法配对
        if ((K - a[i] % K * pw[lenOf[i]] % K) % K == a[i] % K) --ans;
    }
    printf("%lld\n", ans);
    return 0;
}
