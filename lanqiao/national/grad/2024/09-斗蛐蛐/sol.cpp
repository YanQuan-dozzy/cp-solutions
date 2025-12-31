// 蓝桥杯 2024 国赛 研究生组 · I · 斗蛐蛐
// 状态：(存活集合 mask, 当前行动者 i)。行动者等概率选顺/逆时针攻击该方向第一只存活蛐蛐；
// 攻击成功（概率 a_i）则目标被打倒，失败（1-a_i）不改变站位；无论成败，行动权都交给
// 顺时针方向的下一只存活蛐蛐（题面样例所谓“交换”只是两人回合互换，并非物理换位）。
// 对固定存活集合，失败分支只转移到顺时针后继，形成环上递推 x_i = c_i + b_i·x_succ(i)，
// 成功分支进入更小存活集合（已先算好）。按环轮换展开求解，避免逐边除零。
// 复杂度 O(2^n · n^2)，n ≤ 15。
#include <bits/stdc++.h>
using namespace std;

long long MOD;

long long modpow(long long a, long long e) {
    long long r = 1;
    while (e) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; }
    return r;
}

// 在 mask 中，u 的顺时针下一只存活蛐蛐
int nextClockwise(int mask, int u, int n) {
    for (int step = 1; step <= n; ++step) {
        int v = (u + step) % n;
        if (mask >> v & 1) return v;
    }
    return u;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n >> MOD;
    vector<long long> a(n);
    for (auto &x : a) cin >> x;

    long long inv2 = (MOD + 1) / 2;
    int full = (1 << n) - 1;
    vector<vector<long long>> f(1 << n, vector<long long>(n, 0));

    vector<vector<int>> byCnt(n + 1);
    for (int mask = 0; mask <= full; ++mask)
        byCnt[__builtin_popcount(mask)].push_back(mask);

    for (int k = 1; k <= n; ++k) {
        for (int mask : byCnt[k]) {
            vector<int> alive;
            for (int i = 0; i < n; ++i) if (mask >> i & 1) alive.push_back(i);
            if (k == 1) {
                f[mask][alive[0]] = (alive[0] == 0) ? 1 : 0;
                continue;
            }

            vector<long long> c(n, 0), b(n, 0);
            for (int ii = 0; ii < k; ++ii) {
                int u = alive[ii];
                int cw = alive[(ii + 1) % k];
                int ccw = alive[(ii - 1 + k) % k];

                int mc = mask ^ (1 << cw);                 // 顺时针攻击成功
                int acw = nextClockwise(mc, u, n);
                long long Kcw = f[mc][acw];

                int mcc = mask ^ (1 << ccw);               // 逆时针攻击成功
                int accw = nextClockwise(mcc, u, n);
                long long Kccw = f[mcc][accw];

                long long ai = a[u] % MOD;
                c[u] = ai * ((Kcw + Kccw) % MOD) % MOD * inv2 % MOD;
                b[u] = (1 - ai + MOD) % MOD;
            }

            // 环上递推 x_i = c_i + b_i·x_succ(i)，轮换展开
            long long B = 1;
            for (int ii = 0; ii < k; ++ii) B = B * b[alive[ii]] % MOD;
            long long den = (1 - B + MOD) % MOD;
            long long invden = modpow(den, MOD - 2);

            for (int t = 0; t < k; ++t) {
                long long num = 0, prod = 1;
                for (int step = 0; step < k; ++step) {
                    int u = alive[(t + step) % k];
                    num = (num + prod * c[u]) % MOD;
                    prod = prod * b[u] % MOD;
                }
                f[mask][alive[t]] = num * invden % MOD;
            }
        }
    }

    for (int i = 0; i < n; ++i)
        cout << f[full][i] << (i + 1 == n ? "\n" : " ");
    return 0;
}
