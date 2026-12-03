// 蓝桥杯 2024 国赛 研究生组 · I · 斗蛐蛐
// 题意：n 只蛐蛐编号顺时针围成一圈，从 1 号（下标 0）开始：
//   当前行动者各以 1/2 概率选顺/逆时针，攻击该方向第一只存活者；
//   攻击成功（概率 a_i）则目标被打倒，失败（1-a_i）站位不变；
//   无论成败，行动权交给顺时针下一只存活者。求最后剩下 i 号的概率（模素数 m）。
//
// 状态：f[mask][u][v] = 当前行动者 u 时，最终幸存者为 v 的概率。按存活数从小到大 DP。
// 对行动者 u（顺时针邻居 cw、逆时针邻居 ccw）：
//   成功打倒 cw：概率 a_u/2，进入 mask\{cw}，下一行动者为新环上 u 的顺时针后继；
//   成功打倒 ccw：概率 a_u/2，进入 mask\{ccw}，同理；
//   失败：概率 1-a_u，环不变，行动权交给 u 的顺时针后继 succ(u)。
//   即对每个幸存者 v：x_u(v) = c_u(v) + b_u·x_succ(u)(v)，
//   b_u = 1-a_u，c_u(v) = a_u/2·(f[mask\{cw}][next][v] + f[mask\{ccw}][next][v])。
// 固定 mask 上等式在存活者环上形成环式递推，轮换展开：
//   B = ∏ b_u，x_u(v) = (c_u(v) + b_u·c_succ(v) + … 绕环一周) / (1-B)。
// 环上系数（b_u、乘积、逆元）与 v 无关，只算一遍；基态：仅剩 v 时 f[{v}][v][v]=1。
// 答案：P(v) = f[full][0][v]（初始行动者为 1 号）。
//
// 复杂度：时间 O(2^n·n^3)，空间 O(2^n·n^2)；n ≤ 15。模素数用费马小定理求逆元。
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

ll MOD;

ll modpow(ll a, ll e) {
    ll r = 1;
    a %= MOD;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n >> MOD;
    vector<ll> a(n);
    for (auto &x : a) cin >> x;

    const int full = (1 << n) - 1;
    const int NN = n * n;
    const ll inv2 = (MOD + 1) / 2;

    // 预处理每个 mask 的存活者编号（按编号循环序）
    vector<vector<int>> alive(full + 1);
    for (int mask = 0; mask <= full; ++mask)
        for (int i = 0; i < n; ++i)
            if (mask >> i & 1) alive[mask].push_back(i);

    auto succ = [&](int mask, int u) -> int {
        const vector<int> &al = alive[mask];
        int k = (int)al.size();
        if (k == 1) return u;
        int idx = 0;
        while (al[idx] != u) ++idx;
        return al[(idx + 1) % k];
    };

    vector<int> byCnt[n + 1];
    for (int mask = 0; mask <= full; ++mask)
        byCnt[__builtin_popcount(mask)].push_back(mask);

    // f[mask][u][v]，扁平存储：index = mask*NN + u*n + v
    vector<ll> f((size_t)(full + 1) * NN, 0);

    for (int k = 1; k <= n; ++k) {
        for (int mask : byCnt[k]) {
            const vector<int> &al = alive[mask];
            ll *fmask = &f[(size_t)mask * NN];

            if (k == 1) {
                int v = al[0];
                for (int w = 0; w < n; ++w)
                    fmask[v * n + w] = (w == v ? 1 : 0);
                continue;
            }

            // 每个行动者的两个攻击目标与击倒后的下一行动者
            vector<int> u(k), mc(k), nxtCw(k), mcc(k), nxtCcw(k);
            vector<ll> b(k);
            for (int ii = 0; ii < k; ++ii) {
                u[ii] = al[ii];
                int cw = al[(ii + 1) % k];
                int ccw = al[(ii - 1 + k) % k];
                mc[ii] = mask ^ (1 << cw);
                nxtCw[ii] = succ(mc[ii], u[ii]);
                mcc[ii] = mask ^ (1 << ccw);
                nxtCcw[ii] = succ(mcc[ii], u[ii]);
                b[ii] = (1 - a[u[ii]] % MOD + MOD) % MOD;
            }

            ll B = 1;
            for (int ii = 0; ii < k; ++ii) B = B * b[ii] % MOD;
            ll den = (1 - B + MOD) % MOD;
            ll invden = den ? modpow(den, MOD - 2) : 0;

            // c[ii][v]：成功分支对幸存者 v 的贡献
            vector<ll> c((size_t)k * n, 0);
            for (int ii = 0; ii < k; ++ii) {
                ll ai = a[u[ii]] % MOD;
                const ll *fcw = &f[(size_t)mc[ii] * NN + nxtCw[ii] * n];
                const ll *fccw = &f[(size_t)mcc[ii] * NN + nxtCcw[ii] * n];
                ll coef = ai * inv2 % MOD;
                for (int v = 0; v < n; ++v)
                    c[ii * n + v] = coef * ((fcw[v] + fccw[v]) % MOD) % MOD;
            }

            // 环式递推轮换展开：每个起点 t 绕环累加
            for (int t = 0; t < k; ++t) {
                vector<ll> num(n, 0);
                ll prod = 1;
                for (int step = 0; step < k; ++step) {
                    int ii = (t + step) % k;
                    for (int v = 0; v < n; ++v)
                        num[v] = (num[v] + prod * c[ii * n + v]) % MOD;
                    prod = prod * b[ii] % MOD;
                }
                ll *out = &fmask[u[t] * n];
                for (int v = 0; v < n; ++v)
                    out[v] = num[v] * invden % MOD;
            }
        }
    }

    const ll *ffull = &f[(size_t)full * NN];
    for (int v = 0; v < n; ++v)
        cout << ffull[v] << (v + 1 == n ? "\n" : " ");
    return 0;
}
