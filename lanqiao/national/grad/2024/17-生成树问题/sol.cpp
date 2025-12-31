// 蓝桥杯 2024 国赛 研究生组 · Q · 生成树问题
// 合法生成树要求除 1 外每个点都有编号更小的邻点：等价于每个 i>1 选一个更小的父结点，
// 父结点编号更小即自动构成以 1 为根的递增树。
// x·y 为完全平方数 ⟺ x,y 的平方自由部分相同；同组边权 1，异组边权 0。
// 对结点 i，更小且同组的有 c_i 个：选同组父结点（权 1）c_i 种，异组（权 0）i-1-c_i 种。
// 各结点独立，多项式乘积 ∏((i-1-c_i)+c_i·z) 的系数即各边权和方案数。
// 复杂度 O(n²)（多项式背包），可过 n≤5000 的部分数据。
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 998244353;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    // 筛最小质因子，求每个数的平方自由部分
    vector<int> spf(n + 1, 0);
    for (int i = 2; i <= n; ++i) {
        if (spf[i] == 0) {
            spf[i] = i;
            for (long long j = 1LL * i * i; j <= n; j += i)
                if (spf[j] == 0) spf[j] = i;
        }
    }
    vector<int> sf(n + 1, 1);
    for (int i = 2; i <= n; ++i) {
        int x = i;
        while (x > 1) {
            int p = spf[x], cnt = 0;
            while (x % p == 0) { x /= p; ++cnt; }
            if (cnt & 1) sf[i] *= p;
        }
    }

    unordered_map<int, long long> groupCnt;
    groupCnt[sf[1]] = 1;  // 根结点 1 已在集合中
    vector<long long> dp(1, 1);  // dp[k]：权 1 边恰有 k 条的方案数

    for (int i = 2; i <= n; ++i) {
        long long c = groupCnt[sf[i]];
        long long A = (i - 1 - c) % MOD;  // 权 0 父结点数
        long long B = c % MOD;            // 权 1 父结点数

        vector<long long> ndp(dp.size() + 1, 0);
        for (int k = 0; k < (int)dp.size(); ++k) {
            ndp[k] = (ndp[k] + A * dp[k]) % MOD;
            ndp[k + 1] = (ndp[k + 1] + B * dp[k]) % MOD;
        }
        dp.swap(ndp);
        ++groupCnt[sf[i]];
    }

    for (int k = 0; k < n; ++k) {
        cout << (k < (int)dp.size() ? dp[k] : 0) << "\n";
    }
    return 0;
}
