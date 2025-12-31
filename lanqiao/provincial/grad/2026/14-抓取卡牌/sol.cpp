// 蓝桥杯 2026 省赛 研究生组 · N · 抓取卡牌
//
// 题意：n 种卡牌，基础价值 v_i，数量 a_i。第 k 张（从 1 数）的价值为 floor(v_i / k)。
//       恰好选 X 张，求最大总价值。
// 做法：答案 = 价值最大的 X 张之和。二分出阈值 T（价值 >= T 的卡牌数 >= X 的最大 T），
//       则价值 > T 的必须全取（每种的张数为 min(a_i, v_i/(T+1))，用整除分块逐项累加），
//       剩下的名额再按 T 补。
// 复杂度：O((n + X) log V)
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int n;
    ll X;
    if (scanf("%d %lld", &n, &X) != 2) return 0;
    vector<ll> v(n), a(n);
    for (auto& x : v) scanf("%lld", &x);
    for (auto& x : a) scanf("%lld", &x);
    if (X == 0) { puts("0"); return 0; }

    auto countGE = [&](ll T) -> ll {           // 价值 >= T 的张数（T >= 1）
        ll c = 0;
        for (int i = 0; i < n; ++i) {
            ll m = v[i] / T;
            if (m > a[i]) m = a[i];
            c += m;
            if (c > X) c = X + 1;              // 提前截断防溢出
        }
        return c;
    };
    ll lo = 1, hi = 1000000000LL, T = 0;       // 最大 T 使 countGE(T) >= X（都不够则 T = 0）
    if (countGE(1) >= X) {
        while (lo <= hi) {
            ll mid = (lo + hi) / 2;
            if (countGE(mid) >= X) { T = mid; lo = mid + 1; }
            else hi = mid - 1;
        }
    }

    ll sum = 0, cnt = 0;
    for (int i = 0; i < n; ++i) {
        ll m = min(a[i], v[i] / (T + 1));      // 价值严格大于 T 的张数
        for (ll k = 1; k <= m; ++k) { sum += v[i] / k; ++cnt; }
    }
    sum += (X - cnt) * T;                      // 余下按阈值 T 补齐
    printf("%lld\n", sum);
    return 0;
}
