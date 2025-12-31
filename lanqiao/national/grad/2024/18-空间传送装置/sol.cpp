// 蓝桥杯 2024 国赛 研究生组 · R · 空间传送装置（结果填空）
// 42 阶排列的阶 = 各循环长度的 lcm；要求 lcm 恰好为 2024 = 2^3 · 11 · 23。
// 循环长度只能取 2024 的因子且 ≤42：1,2,4,8,11,22,23。
// DP：dp[i][mask] 表示排好 i 个元素、已覆盖因子 8/11/23 的方案数；
// 考虑最大标号所在循环长度 L，选 L-1 人与其成环：C(i-1,L-1)·(L-1)! 种。
// 答案对 1e9+7 取模：151495483（另用“枚举循环类型代入 N!/(L^k·k!)”独立核对一致）。
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;

int main() {
    const int N = 42;
    vector<long long> fact(N + 1, 1);
    for (int i = 1; i <= N; ++i) fact[i] = fact[i - 1] * i % MOD;

    vector<int> lens = {1, 2, 4, 8, 11, 22, 23};
    auto cov = [](int L) {
        int m = 0;
        if (L % 8 == 0) m |= 1;
        if (L % 11 == 0) m |= 2;
        if (L % 23 == 0) m |= 4;
        return m;
    };

    vector<vector<long long>> dp(N + 1, vector<long long>(8, 0));
    dp[0][0] = 1;

    for (int i = 1; i <= N; ++i) {
        for (int L : lens) {
            if (L > i) continue;
            // C(i-1, L-1) * (L-1)! = (i-1)! / (i-L)!
            long long ways = fact[i - 1];
            long long den = fact[i - L];
            // 模非素数问题不出现于本填空（MOD=1e9+7 为素数），用快速幂求逆
            long long invDen = 1, base = den, e = MOD - 2;
            while (e) {
                if (e & 1) invDen = invDen * base % MOD;
                base = base * base % MOD;
                e >>= 1;
            }
            ways = ways * invDen % MOD;
            int m = cov(L);
            for (int mask = 0; mask < 8; ++mask) {
                if (dp[i - L][mask] == 0) continue;
                dp[i][mask | m] = (dp[i][mask | m] + dp[i - L][mask] * ways) % MOD;
            }
        }
    }

    cout << dp[N][7] << "\n";  // 151495483
    return 0;
}
