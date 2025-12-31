// 蓝桥杯 2022 国赛 C/C++ A 组 · F · 环境治理
// 题意：完全图上按 0,1,...,n-1 轮流改善相连道路；第 day 天后求全源最短路之和 P，
//       问最少多少天 P≤Q；初始已满足输出 0，永远不满足输出 -1。
// 做法：第 day 天城市 i 被改善次数 v[i]=day/n + (day%n>i ? 1:0)；
//       边权 w[i][j]=max(L[i][j], D[i][j]-v[i]-v[j])，Floyd 求全源最短路并求和。
//       P 随天数单调不增，二分最小可行天数；若上界天数仍不满足则 -1。
// 复杂度：每次 check O(n³)，二分 O(log U)，n≤100。
#include <bits/stdc++.h>
using namespace std;

const int N = 105;
const long long INF = 0x3f3f3f3f3f3f3f3fLL;

int n;
long long Q;
long long D[N][N], L[N][N], w[N][N];

// 第 day 天后的全源最短路之和
long long check(int day) {
    // 边两端各改善一次，故每条边减去 v[i]+v[j]
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            w[i][j] = max(L[i][j], D[i][j] -
                       (day / n + (day % n > i ? 1 : 0)) -
                       (day / n + (day % n > j ? 1 : 0)));

    for (int k = 0; k < n; ++k)
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                w[i][j] = min(w[i][j], w[i][k] + w[k][j]);

    long long sum = 0;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            sum += w[i][j];
    return sum;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> Q;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) cin >> D[i][j];
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) cin >> L[i][j];

    if (check(0) <= Q) {
        cout << 0 << '\n';
        return 0;
    }

    int lo = 0, hi = 2000000;  // 足够把所有道路压到下限
    if (check(hi) > Q) {
        cout << -1 << '\n';
        return 0;
    }
    while (lo < hi) {
        int mid = (lo + hi) >> 1;
        if (check(mid) <= Q) hi = mid;
        else lo = mid + 1;
    }
    cout << lo << '\n';
    return 0;
}
