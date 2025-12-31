// 蓝桥杯 2021 国赛 C/C++ A 组 · G · 冰山
// 题意：每天所有冰山同增同减 X；变化后 ≤0 消失，>k 分裂成一座 k 和 (V-k) 座 1；
//       结束时漂来一座 Y。求每天结束时总体积 mod 998244353。
// 做法：所有冰山共享同一偏移 add，映射里存残量 r=实际体积-add 并按残量聚合计数。
//       消失取最小残量 r≤-add；分裂取最大残量 r>k-add，替换为 k 残量与 1 残量（批量计数）。
//       总体积 S=Σcnt·r + add·C。复杂度 O((n+m) log(n+m))，避免逐座分裂导致的爆炸。
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll MOD = 998244353;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    ll k;
    cin >> n >> m >> k;

    map<ll, ll> mp;   // 残量 r -> 冰山数量
    ll R = 0;         // Σ cnt·r
    ll C = 0;         // 冰山总数
    ll add = 0;       // 全局偏移：实际体积 = r + add

    for (int i = 0; i < n; ++i) {
        ll v;
        cin >> v;
        mp[v]++;
        R += v;
        C++;
    }

    while (m--) {
        ll X, Y;
        cin >> X >> Y;
        add += X;

        // 变化后 ≤0：残量 r ≤ -add，永远消失
        while (!mp.empty() && mp.begin()->first <= -add) {
            auto it = mp.begin();
            ll r = it->first, c = it->second;
            R -= r * c;
            C -= c;
            mp.erase(it);
        }

        // 变化后 >k：残量 r > k-add，分裂为一座 k 和 (v-k) 座 1
        ll thr = k - add;
        while (!mp.empty() && mp.rbegin()->first > thr) {
            auto it = prev(mp.end());
            ll r = it->first, c = it->second;
            mp.erase(it);
            ll v = r + add;          // 分裂前实际体积
            ll ones = v - k;         // 产生的 1 体积冰山数量
            R -= r * c;
            ll rk = k - add;         // 体积 k 冰山的残量
            mp[rk] += c;
            R += rk * c;
            ll ro = 1 - add;         // 体积 1 冰山的残量
            mp[ro] += c * ones;
            R += ro * c * ones;
            C += c * ones;
        }

        // 漂来一座体积 Y 的冰山
        if (Y > 0) {
            ll ry = Y - add;
            mp[ry]++;
            R += ry;
            C++;
        }

        ll S = R + add * C;
        S %= MOD;
        if (S < 0) S += MOD;
        cout << S << "\n";
    }
    return 0;
}
