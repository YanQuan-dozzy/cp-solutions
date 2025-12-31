// 蓝桥杯 2026 省赛 C/C++ C 组 · H · 回收处理
//
// 题意：3N 个部件，选 N 个回收（总收益 R）、随后 N 个处理（总成本 C），
//       要求所有回收部件都在所有处理部件之前，求 R - C 的最大值。
// 做法：枚举分界 x（回收组取自 [1,x]，处理组取自 [x+1,3N]，N <= x <= 2N）：
//       回收取前缀里最大的 N 个，处理取后缀里最小的 N 个。
//       用大小为 N 的堆维护「前缀最大 N 个之和」与「后缀最小 N 个之和」，逐个分界取最大。
// 复杂度：O(n log n)
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    int n = 3 * N;
    vector<ll> a(n + 1);
    for (int i = 1; i <= n; ++i) scanf("%lld", &a[i]);

    const ll NEG = LLONG_MIN / 2;
    vector<ll> pre(n + 1, NEG), suf(n + 2, NEG);

    priority_queue<ll, vector<ll>, greater<ll>> minHeap;   // 前缀最大的 N 个
    ll sum = 0;
    for (int i = 1; i <= 2 * N; ++i) {
        minHeap.push(a[i]);
        sum += a[i];
        if ((int)minHeap.size() > N) { sum -= minHeap.top(); minHeap.pop(); }
        if ((int)minHeap.size() == N) pre[i] = sum;
    }

    priority_queue<ll> maxHeap;                            // 后缀最小的 N 个
    sum = 0;
    for (int i = n; i >= 1; --i) {
        maxHeap.push(a[i]);
        sum += a[i];
        if ((int)maxHeap.size() > N) { sum -= maxHeap.top(); maxHeap.pop(); }
        if ((int)maxHeap.size() == N) suf[i] = sum;
    }

    ll best = NEG;
    for (int x = N; x <= 2 * N; ++x) {
        if (pre[x] == NEG || suf[x + 1] == NEG) continue;
        best = max(best, pre[x] - suf[x + 1]);
    }
    printf("%lld\n", best);
    return 0;
}
