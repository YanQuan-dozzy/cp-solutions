// 蓝桥杯 2025 省赛 C/C++ B 组 · E · 画展布置
// 选定 M 幅画后按艺术价值单调排列最优：相邻项平方单调，L 望远镜求和后
// 恰为 max(A²)-min(A²)（乱序只会让 |Δ平方| 之和更大）。
// 于是排序后只需枚举长度 M 的连续窗口，取 a[i+M-1]²-a[i]² 的最小值。
// 复杂度 O(N log N)。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<ll> a(n);
    for (int i = 0; i < n; ++i) scanf("%lld", &a[i]);
    sort(a.begin(), a.end());
    ll ans = LLONG_MAX;
    for (int i = 0; i + m - 1 < n; ++i) {
        ll lo = a[i] * a[i], hi = a[i + m - 1] * a[i + m - 1];
        ans = min(ans, hi - lo);
    }
    printf("%lld\n", ans);
    return 0;
}
