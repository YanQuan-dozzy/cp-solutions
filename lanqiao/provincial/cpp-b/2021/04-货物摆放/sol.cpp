// 蓝桥杯 2021 省赛 B 组 D · 货物摆放
//
// 题意：n = 2021041820210418（16 位），求有序三元组 (L, W, H) 满足 L*W*H = n 的个数。
//
// 做法：L、W、H 必然都是 n 的约数。先 O(sqrt(n)) 枚举出全部约数（约 4.5e7 次循环，
//   实测 0.3 秒），再在约数集合里枚举 a、b，令 c = n / (a*b)，
//   检查 c 是否为整数且也出现在约数集合里（用 set 查询）。
//
//   约数个数不多（这个 n 只有 128 个约数），集合内二重循环完全够用。
// 答案：2430
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int main() {
    const ll n = 2021041820210418LL;

    set<ll> divs;
    for (ll d = 1; d * d <= n; ++d)
        if (n % d == 0) { divs.insert(d); divs.insert(n / d); }

    vector<ll> v(divs.begin(), divs.end());
    long long ans = 0;
    for (ll a : v)
        for (ll b : v) {
            ll prod = a * b;
            if (prod > n || n % prod != 0) continue;
            ll c = n / prod;
            if (divs.count(c)) ++ans;
        }
    printf("%lld\n", ans);
    return 0;
}
