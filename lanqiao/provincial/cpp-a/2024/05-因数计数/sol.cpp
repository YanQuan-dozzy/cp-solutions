// 蓝桥杯 2024 省赛 C/C++ A 组 E · 因数计数
//
// 题意：统计有序四元组 (i,j,k,l)（四个下标互不相同）的数量，满足 a_i | a_k 且 a_j | a_l。
// 做法：先不管「下标互不相同」，记
//   cnt[v] = 值 v 出现次数，mul[v] = 值是 v 的倍数的下标数 - 1（去掉自己这一个），
//   fac[v] = 值整除 v 的下标数 - 1。
//   只要求 a_i|a_k、a_j|a_l 且 i≠k、j≠l 时，答案是 E^2，E = Σ_v cnt[v]·mul[v]。
//   再把 i=j、i=l、j=k、k=l 四种重合用容斥扣掉，展开并合并同类项后只剩
//     ans = E^2 + E - Σ_v [ cnt_v·mul_v^2 + cnt_v·fac_v^2 + 2·cnt_v·fac_v·mul_v ] + Σ_v cnt_v(cnt_v-1)。
//   mul/fac 用调和级数筛法 O(V log V) 求出。
// 复杂度：O(n + V log V)，V = max(a)；答案可达 1e20，需 __int128。
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef __int128 lll;

static void print128(lll x) {
    if (x == 0) { puts("0"); return; }
    string s;
    while (x > 0) { s.push_back(char('0' + (int)(x % 10))); x /= 10; }
    reverse(s.begin(), s.end());
    puts(s.c_str());
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> a(n);
    int maxa = 0;
    for (int i = 0; i < n; ++i) {
        scanf("%d", &a[i]);
        maxa = max(maxa, a[i]);
    }

    vector<int> cnt(maxa + 1, 0);
    for (int x : a) ++cnt[x];

    vector<ll> fac(maxa + 1, 0), mul(maxa + 1, 0);
    for (int v = 1; v <= maxa; ++v) {
        if (!cnt[v]) continue;
        fac[v] += cnt[v] - 1;                 // 同值之间互相整除
        mul[v] += cnt[v] - 1;
        for (int m = v + v; m <= maxa; m += v) {
            fac[m] += cnt[v];                 // v 整除 m：v 是 m 的因数
            mul[v] += cnt[m];                 // m 是 v 的倍数：m 计入 v 的倍数个数
        }
    }

    ll E = 0;
    for (int v = 1; v <= maxa; ++v)
        if (cnt[v]) E += (ll)cnt[v] * mul[v];

    lll ans = (lll)E * E + E;
    for (int v = 1; v <= maxa; ++v) {
        if (!cnt[v]) continue;
        ll c = cnt[v], mu = mul[v], fa = fac[v];
        ans -= (lll)c * mu * mu;
        ans -= (lll)c * fa * fa;
        ans -= (lll)2 * c * fa * mu;
        ans += (lll)c * (c - 1);
    }
    print128(ans);
    return 0;
}
