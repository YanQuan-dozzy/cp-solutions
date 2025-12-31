// 蓝桥杯 2023 国赛 C/C++ B 组 · H · 抓娃娃
// 编程：n 条线段、m 个区间，统计每个区间框住至少一半长度的线段数。
// 做法：线段中点（二倍坐标 l+r）落在区间二倍端点 [2L, 2R] 内即被框住
//       （题面保证区间长度 >= 线段长度，中点判据与“覆盖至少一半”等价）。
//       对 l+r 计数做前缀和，询问直接区间求和。坐标 <=1e6，二倍后 <=2e6。
// 复杂度 O(n + m + 2e6)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    const int MAXC = 2000005;
    vector<int> mp(MAXC, 0);

    for (int i = 0; i < n; ++i) {
        int l, r;
        cin >> l >> r;
        ++mp[l + r];  // 二倍中点
    }
    for (int i = 1; i < MAXC; ++i) mp[i] += mp[i - 1];

    for (int i = 0; i < m; ++i) {
        int L, R;
        cin >> L >> R;
        int lo = 2 * L, hi = 2 * R;
        int res = mp[hi] - (lo > 1 ? mp[lo - 1] : 0);
        cout << res << "\n";
    }
    return 0;
}
