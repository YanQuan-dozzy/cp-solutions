// 蓝桥杯 2025 国赛 C/C++ B 组 · B · 互质藏卡
// 题意：从 1..17600 中选 2025 个两两互质的数，方案数 mod 1e9+7。
// 做法：17600 以内质数共 2024 个；两两互质集合达到 2025 个时，必为 {1} 外加每个质数
//       取一个纯质数幂 p^e（同一质数的不同次方不能同选）。对每个质数统计 ≤17600 的
//       次方个数，所有个数相乘即方案数。
// 复杂度：线性筛 O(17600)；答案：174149196。
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;
const int LIMIT = 17600;

int main() {
    vector<bool> vis(LIMIT + 1, false);
    vector<int> primes;
    for (int i = 2; i <= LIMIT; ++i) {
        if (!vis[i]) primes.push_back(i);
        for (int p : primes) {
            if (1LL * i * p > LIMIT) break;
            vis[i * p] = true;
            if (i % p == 0) break;
        }
    }

    long long ans = 1;
    for (int p : primes) {
        int cnt = 0;
        long long v = p;
        while (v <= LIMIT) {
            ++cnt;
            if (v > LIMIT / p) break;
            v *= p;
        }
        ans = ans * cnt % MOD;
    }
    cout << ans << "\n";
    return 0;
}
