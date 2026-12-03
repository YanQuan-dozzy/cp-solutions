// 蓝桥杯 2021 国赛 C/C++ A 组 · G · 冰山（题号 1560，洛谷 P8767）
// 题意：每天所有冰山同增同减 X；变化后 <=0 永远消失，>k 分裂为一座 k 和 (V-k) 座 1；
//       结束时漂来一座 Y。求每天结束时总体积 mod 998244353。
// 做法：所有冰山共享同一偏移 add，映射里存残量 r = 实际体积 - add，并按残量聚合计数。
//   - 消失：实际体积 r+add <= 0，即 r <= -add，取最小残量整组删除；
//   - 分裂：实际体积 r+add > k，即 r > k-add，整组替换为 c 座 k 与 c*(v-k) 座 1；
//   - 漂来 Y：残量 Y-add 入组。
// 关键：冰山数量与体积累加和都可能远超 int64（judge 中 R 可达 10^20 量级），
//       因此 cnt/R/C 一律按模 998244353 维护；消失/分裂的阈值判断只用精确偏移 add。
// 复杂度：每个残量组至多插入、删除一次，时间 O((n+m) log(n+m))，空间 O(n+m)。
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll MOD = 998244353;

// 取模乘法（两个因子先各自归一化到 [0,MOD)）
static inline ll mul(ll a, ll b) {
    a %= MOD; if (a < 0) a += MOD;
    b %= MOD; if (b < 0) b += MOD;
    return a * b % MOD;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    ll k;
    cin >> n >> m >> k;

    map<ll, ll> mp;   // 残量 r -> 冰山数量（模 MOD）
    ll R = 0;         // Σ cnt·r（模 MOD）
    ll C = 0;         // 冰山总数（模 MOD）
    ll add = 0;       // 全局偏移：实际体积 = r + add（精确值，用于阈值判断）

    for (int i = 0; i < n; ++i) {
        ll v;
        cin >> v;
        mp[v] = (mp[v] + 1) % MOD;
        R = (R + v) % MOD;
        C = (C + 1) % MOD;
    }

    while (m--) {
        ll X, Y;
        cin >> X >> Y;
        add += X;

        // 变化后 <=0：残量 r <= -add，永远消失
        while (!mp.empty() && mp.begin()->first <= -add) {
            auto it = mp.begin();
            ll r = it->first, c = it->second;
            R = (R - mul(r, c) + MOD) % MOD;
            C = (C - c + MOD) % MOD;
            mp.erase(it);
        }

        // 变化后 >k：残量 r > k-add，分裂为 c 座 k 与 c*(v-k) 座 1
        ll thr = k - add;
        while (!mp.empty() && mp.rbegin()->first > thr) {
            auto it = prev(mp.end());
            ll r = it->first, c = it->second;
            mp.erase(it);
            ll v = r + add;          // 分裂前实际体积
            ll ones = v - k;         // 每座原冰山拆出的 1 体积冰山数量
            // 移除原组
            R = (R - mul(r, c) + MOD) % MOD;
            C = (C - c + MOD) % MOD;
            // 体积 k 的冰山：残量 k-add（c 座，计数加回 C）
            ll rk = k - add;
            mp[rk] = (mp[rk] + c) % MOD;
            R = (R + mul(rk, c)) % MOD;
            C = (C + c) % MOD;
            // 体积 1 的冰山：残量 1-add，数量 c*ones
            ll ro = 1 - add;
            ll onesCnt = mul(c, ones);
            mp[ro] = (mp[ro] + onesCnt) % MOD;
            R = (R + mul(ro, onesCnt)) % MOD;
            C = (C + onesCnt) % MOD;
        }

        // 漂来一座体积 Y 的冰山（Y=0 表示没有）
        if (Y > 0) {
            ll ry = Y - add;
            mp[ry] = (mp[ry] + 1) % MOD;
            R = (R + ry % MOD + MOD) % MOD;
            C = (C + 1) % MOD;
        }

        // 总体积 S = Σ cnt·(r+add) = R + add·C，输出模 MOD
        ll S = (R + mul(add, C)) % MOD;
        if (S < 0) S += MOD;
        cout << S << "\n";
    }
    return 0;
}
