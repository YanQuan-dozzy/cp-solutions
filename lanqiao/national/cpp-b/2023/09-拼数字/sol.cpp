// 蓝桥杯 2023 国赛 C/C++ B 组 · I · 拼数字
// 编程：用恰好 N 个 '2'、M 个 '3' 拼一个能被 2023 整除的最大数；无解输出 -1。
// 说明：本实现对总长度 <= EXACT_LIMIT 的情形用后缀可达性 bitset DP 做精确贪心；
//       超过阈值时退化为“全 3 前缀 + 全 2 后缀”的构造校验，不保证满分（见 README 存疑说明）。
// 精确部分复杂度 O(L * 2023 * L/64)，仅用于小规模。
#include <bits/stdc++.h>
using namespace std;

const int MOD = 2023;
const int EXACT_LIMIT = 500;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long N, M;  // N 个 2，M 个 3
    cin >> N >> M;
    long long L = N + M;

    // 全 3 在前、全 2 在后的基准构造（回退路径用）
    auto checkDivisible = [&](const string &s) -> bool {
        long long r = 0;
        for (char c : s) r = (r * 10 + (c - '0')) % MOD;
        return r == 0;
    };

    if (L > EXACT_LIMIT) {
        string base = string(M, '3') + string(N, '2');
        if (checkDivisible(base)) cout << base << "\n";
        else cout << -1 << "\n";
        return 0;
    }

    int len = (int)L;
    // f[k][r]：长度 k 的后缀中，余数为 r 时可取到的 '3' 个数集合（bitset）
    vector<vector<bitset<505>>> f(len + 1, vector<bitset<505>>(MOD));
    f[0][0].set(0);
    for (int k = 0; k < len; ++k) {
        for (int r = 0; r < MOD; ++r) {
            if (f[k][r].none()) continue;
            f[k + 1][(10 * r + 2) % MOD] |= f[k][r];
            f[k + 1][(10 * r + 3) % MOD] |= (f[k][r] << 1);
        }
    }

    vector<int> pow10(len + 1);
    pow10[0] = 1;
    for (int i = 1; i <= len; ++i) pow10[i] = pow10[i - 1] * 10 % MOD;

    // 整体可行性：长度 len、M 个 3、余数 0 可达
    if (!f[len][0].test((int)M)) {
        cout << -1 << "\n";
        return 0;
    }

    string ans;
    long long rem = 0, twos = N, threes = M;
    for (int pos = 0; pos < len; ++pos) {
        int remain = len - pos - 1;
        bool take3 = false;
        if (threes > 0) {
            long long nrem = (rem * 10 + 3) % MOD;
            int need = (MOD - (int)(nrem * pow10[remain] % MOD)) % MOD;
            if (f[remain][need].test((int)(threes - 1))) take3 = true;
        }
        if (take3) {
            ans.push_back('3');
            rem = (rem * 10 + 3) % MOD;
            --threes;
        } else {
            ans.push_back('2');
            rem = (rem * 10 + 2) % MOD;
            --twos;
        }
    }

    if (rem != 0) cout << -1 << "\n";
    else cout << ans << "\n";
    return 0;
}
