// 蓝桥杯 2020 省赛第二场 C/C++ A 组 H · 超级胶水
//
// 题意：n 颗石子排成一排，每次只能合并相邻两颗，代价是两者重量之积，求合并成一堆的最小总代价。
// 做法：关键结论——总代价与合并顺序无关，恒等于 sum_{i<j} w_i*w_j。
//       因为「左侧这一堆的总重 × 右侧这一堆的总重」展开后，每一对原始石子恰好被计入一次。
//       于是边读入边用前缀和累加 w_i * (w_1 + ... + w_{i-1})。
// 复杂度：O(n)，n <= 1e5、w_i <= 1000，答案 <= 5e15 用 long long。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    ll prefix = 0, ans = 0;
    for (int i = 0; i < n; ++i) {
        ll w;
        cin >> w;
        ans += prefix * w;  // 与前面每颗石子各配对一次
        prefix += w;
    }
    cout << ans << '\n';
    return 0;
}
