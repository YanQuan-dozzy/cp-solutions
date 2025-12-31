// 蓝桥杯 2026 省赛 研究生组 · G · 综合应变指标
//
// 题意：选 1<=i<j<k<N 切成四段，最大化 |段1和|+|段2和|+|段3和|+|段4和|。
// 做法：记前缀和 P。指标 = |P_i| + |P_j - P_i| + |P_k - P_j| + |P_N - P_k|。
//       对固定 j，左半只依赖 i<j，右半只依赖 k>j，且 |x-y| = max(x-y, y-x) 可拆绝对值：
//         左(j)  = max(P_j + max_i(|P_i|-P_i), -P_j + max_i(|P_i|+P_i))
//         右(j)  = max(-P_j + max_k(P_k+|P_N-P_k|), P_j + max_k(-P_k+|P_N-P_k|))
//       两个 max 用前缀/后缀最大值预处理。
// 复杂度：O(N)
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<ll> P(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        ll x;
        scanf("%lld", &x);
        P[i] = P[i - 1] + x;
    }
    const ll NEG = LLONG_MIN / 4;
    // 前缀：i ∈ [1, t]
    vector<ll> preA(n + 1, NEG), preB(n + 1, NEG);
    for (int t = 1; t <= n; ++t) {
        ll v = llabs(P[t]);
        preA[t] = max(preA[t - 1], v - P[t]);
        preB[t] = max(preB[t - 1], v + P[t]);
    }
    // 后缀：k ∈ [t, n-1]
    vector<ll> sufA(n + 2, NEG), sufB(n + 2, NEG);
    for (int t = n - 1; t >= 1; --t) {
        ll v = llabs(P[n] - P[t]);
        sufA[t] = max(sufA[t + 1], P[t] + v);
        sufB[t] = max(sufB[t + 1], -P[t] + v);
    }
    ll ans = NEG;
    for (int j = 2; j <= n - 2; ++j) {
        ll left = max(P[j] + preA[j - 1], -P[j] + preB[j - 1]);
        ll right = max(-P[j] + sufA[j + 1], P[j] + sufB[j + 1]);
        ans = max(ans, left + right);
    }
    printf("%lld\n", ans);
    return 0;
}
