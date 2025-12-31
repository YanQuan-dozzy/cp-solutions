// 蓝桥杯 2025 赛 C/C++ C 组 · D · 最短距离
//
// 题意：一维直线上 n 台显示器、n 个插座，一一配对连电源线，求总线长最小。
// 做法：排序后对应位置相连（经典结论：一维最优匹配不交叉），答案为 Σ|x_i - y_i|（同序）。
// 复杂度：O(n log n)
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<ll> x(n), y(n);
    for (ll& v : x) scanf("%lld", &v);
    for (ll& v : y) scanf("%lld", &v);
    sort(x.begin(), x.end());
    sort(y.begin(), y.end());
    ll ans = 0;
    for (int i = 0; i < n; ++i) ans += llabs(x[i] - y[i]);
    printf("%lld\n", ans);
    return 0;
}
