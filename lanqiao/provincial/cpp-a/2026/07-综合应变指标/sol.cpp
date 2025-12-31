// 蓝桥杯 2026 省赛 C/C++ A 组 · G · 综合应变指标
// 组别：C/C++ A 组
// 洛谷 P16230  https://www.luogu.com.cn/problem/P16230
// 题意：把序列切成四个非空连续段，最大化四段和的绝对值之和。
// 做法：设前缀和 P，目标 = |P_i| + |P_j - P_i| + |P_k - P_j| + |P_N - P_k|。
//       按段做 DP：f1[i] = |P_i|，f_{t}[i] = max_{j<i} ( f_{t-1}[j] + |P_i - P_j| )。
//       把绝对值拆开，转移只依赖两个滚动前缀最值：
//         max_j (f[j] + P_j) - P_i  与  max_j (f[j] - P_j) + P_i。
//       四层各扫一遍，O(N)。
// 复杂度：O(N)
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const ll INF = (1LL << 62);

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    vector<ll> pre(N + 1, 0);
    for (int i = 1; i <= N; ++i) {
        ll x;
        scanf("%lld", &x);
        pre[i] = pre[i - 1] + x;
    }

    vector<ll> f1(N + 1), f2(N + 1), f3(N + 1), f4(N + 1);
    for (int i = 1; i <= N; ++i) f1[i] = llabs(pre[i]);

    auto step = [&](const vector<ll>& from, vector<ll>& to) {
        ll bestPlus = -INF, bestMinus = -INF;
        for (int i = 1; i <= N; ++i) {
            bestPlus = max(bestPlus, from[i] + pre[i]);    // max(f[j] + P_j)，j <= i
            bestMinus = max(bestMinus, from[i] - pre[i]);  // max(f[j] - P_j)，j <= i
            to[i] = max(bestMinus + pre[i], bestPlus - pre[i]);
        }
    };

    step(f1, f2);
    step(f2, f3);
    step(f3, f4);
    printf("%lld\n", f4[N]);
    return 0;
}
