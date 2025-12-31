// 蓝桥杯 2023 国赛 研究生组 · P · 等腰三角形
// 题意：每次 ±1，使序列中存在三个数可组成等腰三角形，求最少操作次数。
// 做法：枚举三元组，排序 x<=y<=z。分别尝试把任意两根调到相等（取二者之间的值），
//       第三根作为底边并校验三角形条件 底边<2·腰；另考虑等边（统一到中位数）。
// 说明：本实现为 O(n^3) 枚举，可编译；大规模数据需按排序后相邻三元组优化。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;

    long long ans = LLONG_MAX;
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            for (int k = j + 1; k < n; ++k) {
                vector<long long> v = {a[i], a[j], a[k]};
                sort(v.begin(), v.end());
                long long x = v[0], y = v[1], z = v[2];
                // 等边：统一到 y
                ans = min(ans, z - x);
                // 相等腰为 x,y；底边 z
                if (z < 2 * y) ans = min(ans, y - x);
                // 相等腰为 y,z；底边 x
                if (x < 2 * y) ans = min(ans, z - y);
                // 相等腰为 x,z；底边 y
                long long t = (x + z) / 2;
                if (y < 2 * t) ans = min(ans, z - x);
            }

    cout << (ans == LLONG_MAX ? 0 : ans) << "\n";
    return 0;
}
